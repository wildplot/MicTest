# I2C USB Microphone

RP2040 firmware that reads audio samples from an ADS1115 over I2C and presents
them as a USB audio input using TinyUSB.

The ADS1115 is limited to 860 samples per second, so this is a low-rate test
implementation rather than a full-bandwidth audio interface.

## Hardware

- RP2040 board, such as a Raspberry Pi Pico
- ADS1115 ADC, address `0x48`
- Default I2C wiring: SDA on GPIO 2 and SCL on GPIO 3, using I2C1

## Build

The included `.devcontainer` provides the Pico SDK toolchain. With the container
open, configure and build from the repository root:

```sh
cmake -S . -B build -DPICO_BOARD=pico
cmake --build build
```

The firmware image is generated at `build/usb_microphone.uf2`. Hold the board's
BOOTSEL button while connecting it over USB, then copy the UF2 file to the
mounted Pico drive.

## License

[Apache-2.0 License](LICENSE). TinyUSB is used for USB audio support.
