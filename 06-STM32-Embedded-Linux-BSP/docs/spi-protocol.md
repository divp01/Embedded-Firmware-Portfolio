# SPI Protocol: STM32F103 (slave) <-> BeagleBone Black (master)

Status: design draft. Not hardware tested.

## 1. Link settings

- Master: BeagleBone Black SPI controller. Slave: STM32F103 SPI1.
- SPI mode 0 (CPOL=0, CPHA=0), 8-bit, MSB first.
- Clock: start at 1 MHz.
- Wires: SCK, MOSI, MISO, NSS (chip select, active low), GND. 3.3V only.
- Multi-byte fields are little-endian.

## 2. Transaction model

- SPI is full duplex. The master drives the clock. The slave cannot start a transfer.
- Every transaction is exactly 16 bytes (FRAME_SIZE).
- The master sends a frame on MOSI (a command, or all zeros if idle).
- At the same time it receives a frame on MISO (the latest STM32 message).
- Unused bytes are padded with 0x00.
- The STM32 must preload its reply before the master starts clocking. So the reply is one transaction old.
- The master polls at a fixed interval (for example 100 ms).

## 3. Frame format

| Offset | Field   | Size | Description                     |
|--------|---------|------|---------------------------------|
| 0      | SOF     | 1    | Start byte, always 0xAA         |
| 1      | TYPE    | 1    | Message type                    |
| 2      | LEN     | 1    | Payload length, 0 to 12         |
| 3      | PAYLOAD | LEN  | Message data                    |
| 3+LEN  | CRC8    | 1    | CRC-8 over TYPE, LEN, PAYLOAD   |
| after  | PAD     | rest | 0x00 up to 16 bytes             |

- Idle: the first byte is 0x00 (not 0xAA). The receiver ignores the frame.
- Maximum payload: 16 - 3 header bytes - 1 CRC byte = 12 bytes.

## 4. Message types

| TYPE | Name        | Direction      | LEN | Payload |
|------|-------------|----------------|-----|---------|
| 0x01 | SENSOR_DATA | STM32 to Linux | 9   | seq u8, temp_x100 i16, hum_x100 u16, press_pa u32 |
| 0x02 | LED_CMD     | Linux to STM32 | 1   | 0 = off, 1 = on, 2 = toggle |
| 0x03 | STATUS      | STM32 to Linux | 2   | last TYPE u8, result u8 (0 ok, 1 bad CRC, 2 bad LEN, 3 bad TYPE) |

- temp_x100: temperature in 0.01 degC (2534 = 25.34 C).
- hum_x100: relative humidity in 0.01 % (4500 = 45.00 %).
- press_pa: pressure in Pa (101325 = 1013.25 hPa).
- seq: increases by 1 per SENSOR_DATA frame, wraps at 255. The master uses it to detect lost frames.

## 5. CRC-8

- Polynomial 0x07, initial value 0x00, no reflection, no final XOR (CRC-8/SMBUS).
- Check value: the CRC of the ASCII string "123456789" is 0xF4.

## 6. Receiver validation

Checked in this order. Drop the frame on the first failure.

1. Byte 0 is 0xAA (otherwise it is idle).
2. LEN is 12 or less.
3. CRC8 matches.
4. TYPE is known and LEN is correct for that type.

Counters to keep (used later for logs and statistics): frames_ok, crc_errors, len_errors, type_errors, seq_gaps.

## 7. Examples

SENSOR_DATA: seq 1, 25.34 C, 45.00 %, 101325 Pa.

    AA 01 09 01 E6 09 94 11 4D 8B 01 00 04 00 00 00

LED_CMD toggle:

    AA 02 01 02 CD 00 00 00 00 00 00 00 00 00 00 00

Each example is 16 bytes (padded with 0x00).