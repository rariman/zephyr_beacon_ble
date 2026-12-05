# Zephyr BLE Beacon

A Zephyr application that initializes Bluetooth LE on an nRF54L15 DK and
advertises an Eddystone-URL beacon. The beacon advertises
`http://www.zephyrproject.org` and the complete Bluetooth device name
`Test beacon`.

## Hardware

- Nordic Semiconductor nRF54L15 DK
- USB cable for power, flashing, and serial output
- A BLE-capable phone or scanner for testing

## Software requirements

- nRF Connect SDK 3.4.0 or a compatible Zephyr SDK
- The nRF54L15 DK toolchain and board support
- VS Code with the nRF Connect extension, or the `west` command-line tool
- A serial terminal or nRF Connect for Desktop RTT/serial tools

## Project configuration

The main settings in `prj.conf` are:

```text
CONFIG_BT=y
CONFIG_LOG=y
CONFIG_BT_DEVICE_NAME="Test beacon"
CONFIG_SERIAL=y
```

The application is compiled from `src/main.c`.

## Build

Open an nRF Connect SDK terminal in the project directory and run:

```shell
west build -b nrf54l15dk/nrf54l15/cpuapp --pristine
```

To use a separate build directory:

```shell
west build -b nrf54l15dk/nrf54l15/cpuapp --pristine --build-dir build_dk
```

The build output is written to `build_dk` when that build directory is used.

## Flash

Connect the nRF54L15 DK by USB, then run:

```shell
west flash --build-dir build_dk
```

You can also flash the generated firmware from nRF Connect for VS Code using
the board and build directory `build_dk`.

## Advertised data

The application starts non-connectable, identity-based BLE advertising after
the Bluetooth controller is initialized.

The advertising payload contains:

- No BR/EDR support flag
- Eddystone 16-bit service UUID `0xFEAA`
- Eddystone-URL frame type (`0x10`)
- TX power value (`0x00`)
- URL scheme prefix `http://www/` (`0x00`)
- URL text `zephyrproject`
- URL suffix `.org` (`0x08`)
- Complete local name `Test beacon`

The reconstructed beacon URL is:

```text
http://www.zephyrproject.org
```

## Testing

1. Build and flash the application.
2. Open the serial or RTT terminal.
3. Reset the board.
4. Look for the log message:

   ```text
   Advertising successfully started as ...
   ```

5. Scan with a BLE app such as nRF Connect or an Eddystone scanner.
6. Confirm that the device appears as `Test beacon` and the beacon URL resolves
   to `http://www.zephyrproject.org`.

## Troubleshooting

### Bluetooth initialization fails

- Confirm that Bluetooth is enabled in `prj.conf`.
- Confirm that the board target is
  `nrf54l15dk/nrf54l15/cpuapp`.
- Check the serial/RTT log for the exact error code.

### Advertising is not visible

- Reset the board after flashing.
- Move the scanner closer to the development kit.
- Confirm that Bluetooth scanning and uncoded 1 Mbps PHY support are enabled
  on the scanner.
- Verify that no other application is already using the BLE controller.
