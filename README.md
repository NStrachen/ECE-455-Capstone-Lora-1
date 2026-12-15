# ECE 455 Water-Quality Logger

This repository contains custom Meshtastic firmware and a local Flask dashboard for a water-quality monitoring node. The target board is a **RAK WisBlock RAK11310** with an SX1262 LoRa radio. It reads a Yosemitech Y4000 sonde, DFRobot SEN0657 weather station, and DS18B20 temperature probes, then sends telemetry through a Meshtastic LoRa mesh.

## Fastest setup

### 1. Install the required software

Install these on Windows 10 or 11:

1. [Git for Windows](https://git-scm.com/download/win)
2. [Visual Studio Code](https://code.visualstudio.com/)
3. [Python 3.11 for Windows](https://www.python.org/downloads/windows/) - select **Add python.exe to PATH** during installation
4. The [PlatformIO IDE extension for VS Code](https://marketplace.visualstudio.com/items?itemName=platformio.platformio-ide)

You can also install the first three with PowerShell:

```powershell
winget install --id Git.Git -e
winget install --id Microsoft.VisualStudioCode -e
winget install --id Python.Python.3.11 -e
```

Restart VS Code after installing PlatformIO. PlatformIO will download the RP2040 toolchain and libraries the first time it builds.

### 2. Download this repository

Open **PowerShell**, then run:

```powershell
cd $HOME\Documents
git clone https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1.git
cd ECE-455-Capstone-Lora-1
code .
```

When VS Code opens, open the [firmware/](firmware/) folder. That folder is the PlatformIO project root.

### 3. Connect the RAK11310

Connect the board to the PC with a USB data cable. Confirm that Windows detects a serial device:

```powershell
cd $HOME\Documents\ECE-455-Capstone-Lora-1\firmware
pio device list
```

The output should show a COM port. It may look like `COM5`, `COM7`, or `COM8`. Keep this port number for the dashboard.

## Build and flash the sensor firmware

Run all firmware commands from [firmware/](firmware/). For the normal **2-minute sensor test cycle**:

```powershell
cd $HOME\Documents\ECE-455-Capstone-Lora-1\firmware
pio run -e rak11310
pio run -e rak11310 -t upload
```

To select a port instead of letting PlatformIO detect it:

```powershell
pio run -e rak11310 -t upload --upload-port COM5
```

Replace `COM5` with the COM port shown by `pio device list`.

To flash the synthetic-LoRa-test firmware:

```powershell
pio run -e rak11310-lora-test -t upload
```

This test build emits synthetic telemetry. Do not use it for field measurements.

### Enter USB bootloader mode

If upload fails, close any open serial monitors, disconnect other applications using the port, and put the RAK11310 into USB bootloader/DFU mode:

1. Press and hold the **white boot button** on the RAK11310 core module.
2. While holding the boot button, plug in the USB-C cable (or, if already powered, press the **reset button** on the RAK19001 base board).
3. Release the white boot button and re-run the upload command.

Do not use `erase_and_flash` unless you intentionally want to erase all board settings.

### Open serial output

```powershell
pio device monitor -b 115200 --port COM5
```

Press `Ctrl+C` to leave the serial monitor.

## Run the local dashboard

The dashboard connects to a Meshtastic node over USB, receives mesh telemetry, stores it in SQLite, and opens in a browser. Use the node directly attached to this PC as the base station.

> **Important:**
> - **Both the remote field node and the USB base node must run this custom firmware.** Stock Meshtastic firmware will not decode the custom temperature-string protobuf packets.
> - **Only one program can hold a COM port at a time.** Close `pio device monitor` or the VS Code Serial Monitor before starting `app.py`.

List COM ports first:

```powershell
pio device list
```

Then replace `COM5` and start the dashboard:

```powershell
cd $HOME\Documents\ECE-455-Capstone-Lora-1\firmware
$env:MESHTASTIC_SERIAL_PORT = "COM5"
python examples\app.py
```

Open [http://127.0.0.1:5000](http://127.0.0.1:5000) in a browser.

The app automatically installs `PyPubSub`, `meshtastic`, and `Flask` if they are missing. The default SQLite database is [firmware/examples/water_monitor.db](firmware/examples/water_monitor.db).

To keep the dashboard connected to a different COM port:

```powershell
$env:MESHTASTIC_SERIAL_PORT = "COM8"
python examples\app.py
```

To use or move the database:

```powershell
$env:WATER_MONITOR_DB = "C:\Users\YourName\Documents\water_monitor.db"
python examples\app.py
```

If `MESHTASTIC_SERIAL_PORT` is omitted, the Meshtastic library attempts to find a node automatically.

> **GPS map visibility:** A node will not appear at its physical location on the dashboard map until its RAK12501 module acquires a valid GPS fix. Expect **5–10 minutes** for a cold lock outdoors and **30–60 minutes** indoors.

## Before testing

- **Connect both the LoRa antenna and the RAK12501 GPS antenna before powering the board.** Powering the radio or GNSS module without an antenna attached can permanently damage the RF hardware.
- Make sure all nodes use the same Meshtastic region, channel, and encryption settings.
- Tune the DC-DC converter potentiometers with a multimeter **before** connecting them to the WisBlock board or sensors (see below).
- Start with USB power while verifying wiring and sensor readings.
- Inspect the sensor and board wiring against the [RAK documentation](RAK%20Documentation/), [schematic PDFs](hardware/power-system/schematics/), and [wiring photos](hardware/power-system/photos/).

## Hardware connections

### WisBlock & power architecture

- **Base board:** RAK19001 Dual IO Base Board
- **Core module:** RAK11310 (RP2040 + SX1262 LoRa)
- **RAK12501 GNSS:** sensor slot E
- **RAK5802 RS485 interface:** IO slot B
- **RAK12002 RTC:** sensor slot B
- **Custom Power PCB:** MOSFET high-side switch (`IRFB3307ZPBF` N-MOS + `FQP27P06` P-MOS) driven by `WB_IO6` to gate the 16 V boost rail between sampling cycles
- **DC-DC converters:** LM2596 buck converter (`5.0 V` output to RAK19001 USB-C input) and MT3608 boost converter (`16.0 V` output to Y4000 and SEN0657)
- **Field power & solar:** 12.8 V 8 Ah LiFePO4 battery, Genasun GV-5-Li-14.2V solar charge controller, and three 10 W 12 V monocrystalline solar panels wired in parallel with blocking diodes

Do not change radio, GPS, RTC, or sensor slots/pins unless the physical board and wiring are also changed. Moving modules across slots will break UART routing (the RP2040 has two hardware UARTs shared between GNSS and RS485) or cause `WB_IO2` (`PIN_GPS_EN`) to power-cycle the GPS when sensors turn off.

### Wiring & power calibration

1. **Calibrate DC-DC converters first:** Before attaching the WisBlock board or external sensors, power the converters from the 12.8 V battery and adjust their trimpots using a multimeter:
   - **LM2596 Buck Converter:** Set `Vout` to **5.0 V** (feeds the RAK19001 USB-C power input).
   - **MT3608 Boost Converter:** Set `Vout` to **16.0 V** (feeds the Y4000 sonde and SEN0657 weather station, both of which require >= 12 V).
2. **Verify pin-to-pin connections:**
   - `WB_IO6` -> Custom Power PCB control input (through `330 Ω` gate resistor to `Q1` `IRFB3307ZPBF`).
   - `WB_IO3` -> DS18B20 `DATA` line with a `4.7 kΩ` pull-up resistor to `3V3_S` (switched by `WB_IO2`).
   - `RAK5802` (`A`, `B`, `GND`) -> Custom Power PCB RS485 bus terminals (shared by Y4000 and SEN0657).
   - `LM2596` (`Vout+`, `Vout-`) -> USB-C cable plugged into the `RAK19001` USB-C port.

### Sensor Modbus parameters

The RS485 bus communicates over Modbus RTU on `Serial1` (`GPIO0` TX, `GPIO1` RX, `WB_IO1` / `GPIO6` DE/RE), separate from the `115200` baud USB debug serial port. Replacement sensors must match the parameters configured in [RS485TelemetryModule.cpp](firmware/src/modules/RS485TelemetryModule.cpp):

- **RS485 Baud Rate:** `9600` bps, 8N1
- **Yosemitech Y4000 Sonde Modbus Slave ID:** `1` (`0x01`)
- **DFRobot SEN0657 Weather Station Modbus Slave ID:** `2` (`0x02`)
- **Modbus Function Codes & Timeout:** `0x03` (Read Holding Registers), `0x06` (Write Holding Registers), `500 ms` response timeout

## Important firmware settings

Edit [firmware/variants/rp2040/rak11310/variant.h](firmware/variants/rp2040/rak11310/variant.h), rebuild, and reflash after changes.

### Automatic Meshtastic preferences

The custom firmware is configured through [firmware/userPrefs.jsonc](firmware/userPrefs.jsonc). Rebuilding and flashing this repository now applies the following factory defaults:

| Meshtastic setting | Automatic value |
| --- | --- |
| Region | `United States (US)` |
| LoRa modem preset | `Long Fast` |
| Use preset | Enabled |
| Primary channel | One channel, with the shared private PSK already stored in `userPrefs.jsonc` |
| Precise position | Enabled on the primary channel with precision `32` |
| GPS mode | Enabled |
| Smart position broadcast | Disabled |
| GPS/update interval | `120` seconds (2 minutes) |
| Position broadcast interval | `120` seconds (2 minutes) |
| Device telemetry | Enabled every `1800` seconds (30 minutes) |
| Power telemetry | Enabled every `1800` seconds (30 minutes) |

These values are factory defaults: they are used on the first boot and after a factory reset. They do **not** overwrite a setting that is already saved in the board's NVS storage. After flashing onto a previously configured board, use the Meshtastic app to perform a factory reset or confirm the exact settings below.

For a uniform fleet with unique names:

1. Flash the custom firmware onto every node.
2. In the Meshtastic app, open the node being configured.
3. Under **Radio Configuration > Device**, set **Role** to `Sensor` unless a different role is required.
4. Under **Radio Configuration > LoRa**, set Region to `US`, **Modem Preset** to `Long Fast`, and enable **Use Preset**.
5. Under **Radio Configuration > Position**, set **GPS Enabled**, disable **Smart Position**, and set **GPS Update Interval** to `2 minutes` while testing.
6. Under **Radio Configuration > Telemetry**, enable **Device Metrics** and set the **Device Metrics Update Interval** to `30 minutes`. Also enable and set **Power Metrics** to `30 minutes` if those controls are available for the installed app version.
7. Open **Channels**, select the primary channel, and confirm it has the same private PSK and enable Precise Position so that GPS values aren't offset when sent over the mesh. Do not set a public or default PSK.
8. Set a unique **Owner / Long Name** and **Short Name** for each physical node. 
9. Save the settings and verify the node restarts.

> Node-name example: `LoRa1-Node1`. Set the short name to a distinguishable 4-character value such as `L1N1`.


| Setting | Purpose |
| --- | --- |
| `USERPREFS_CONFIG_DEVICE_TELEM_UPDATE_INTERVAL` | Time in seconds between Meshtastic device-metrics broadcasts. |
| `USERPREFS_CONFIG_POWER_TELEM_UPDATE_INTERVAL` | Time in seconds between Meshtastic power-metrics broadcasts. |
| `RS485_SENSOR_WARMUP_MS` | Delay after sensor power turns on before sensor polling begins. |
| `RS485_SENSOR_POWER_ON_DURATION_MS` | How long the RS485 sensor rail remains powered. |
| `RS485_SENSOR_POWER_OFF_DURATION_MS` | Delay after a sensor measurement before the next cycle. |
| `RS485_SENSOR_INITIAL_DELAY_MS` | Startup delay before the first measurement. |
| `RS485_SENSOR_POWER_PIN` | GPIO (`WB_IO6`) for external sensor power switching. |
| `PIN_GPS_EN` | GPIO (`WB_IO2`) for RAK12501 GNSS power. |
| `RAK11310_LORA_TEST_MODE` | Enables synthetic LoRa test telemetry in the test build. |
| `RAK11310_LORA_TEST_INTERVAL_MS` | Interval between synthetic test broadcasts. |

To change the field sampling interval from the current test cycle, change `RS485_SENSOR_POWER_OFF_DURATION_MS` in `variant.h`. For example:

```cpp
#define RS485_SENSOR_POWER_OFF_DURATION_MS (30UL * 60UL * 1000UL)
```

This sets a 30-minute cycle. Rebuild and upload the firmware after every compile-time change.

## Key source files

| Path | Purpose |
| --- | --- |
| [firmware/variants/rp2040/rak11310/platformio.ini](firmware/variants/rp2040/rak11310/platformio.ini) | RAK11310 build environment and upload settings |
| [firmware/variants/rp2040/rak11310/variant.h](firmware/variants/rp2040/rak11310/variant.h) | Pins, timing, and build-time options |
| [firmware/src/modules/RS485TelemetryModule.cpp](firmware/src/modules/RS485TelemetryModule.cpp) | Measurement cycle, power switching, and Modbus/RS485 communication |
| [firmware/src/DriverDS18B20.cpp](firmware/src/DriverDS18B20.cpp) | DS18B20 OneWire temperature interface |
| [firmware/examples/app.py](firmware/examples/app.py) | Serial receiver and local web dashboard |
| [firmware/protobufs/meshtastic/temp_string.proto](firmware/protobufs/meshtastic/temp_string.proto) | Custom temperature-string protobuf definition |
| [firmware/protobufs/meshtastic/telemetry.proto](firmware/protobufs/meshtastic/telemetry.proto) | Extended telemetry protobuf definitions for sonde and weather data |
| [hardware/power-system/altium/](hardware/power-system/altium/) | Altium PCB project (`455_PCB.PrjPcb`) and schematics (`Power_Switching_Circuit.SchDoc`, `RS485_Sensors_Circuit.SchDoc`) |
| [hardware/power-system/ltspice/](hardware/power-system/ltspice/) | LTspice simulation file (`Power Switching Circuit.asc`) |
| [hardware/power-system/schematics/](hardware/power-system/schematics/) | Exported schematic PDFs (`Power_System_Circuit.pdf`, `RS485_Sensor_Circuit.pdf`) |
| [hardware/power-system/photos/](hardware/power-system/photos/) | Reference photos of assembled circuit with and without sensors connected |

Generated protobuf files are in [firmware/src/mesh/generated/meshtastic/](firmware/src/mesh/generated/meshtastic/) for C++ firmware (nanopb) and [firmware/examples/meshtastic_custom/](firmware/examples/meshtastic_custom/) for Python. If you modify `.proto` files, regenerate both targets using `protoc` with the nanopb plugin and `--python_out` before rebuilding.

## Troubleshooting

| Problem | Try this |
| --- | --- |
| `pio` is not recognized | Open a new PowerShell, install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html), or use the VS Code **PlatformIO** terminal |
| Board does not upload | Run `pio device list`, close any open serial monitor, replace `COM5` with the correct port, and enter bootloader mode (hold white RAK11310 button while plugging in USB or pressing reset) |
| No COM port appears | Try a USB data cable (not charge-only), another USB port, Device Manager, and USB bootloader mode |
| Dashboard shows no data | Confirm the base node is flashed with this custom firmware, check `MESHTASTIC_SERIAL_PORT`, close PlatformIO's serial monitor so the COM port is unlocked, and match node region/channel settings |
| Node does not appear on map | Wait for the RAK12501 GPS to get a valid fix (5–10 min outdoors, 30–60 min indoors) and verify the GPS antenna is connected |
| Python cannot find a module | Run `python -m pip install --upgrade pip`; the dashboard installs missing packages automatically |
| Dashboard does not open | Open [http://127.0.0.1:5000](http://127.0.0.1:5000) and confirm no other program is using port 5000 |
| Sensor readings are missing | Verify 16.0 V boost output under load, check `WB_IO6` MOSFET switching, verify RS485 A/B polarity, confirm 9600 baud and Modbus slave IDs (`1` for Y4000, `2` for SEN0657), and check `RS485_SENSOR_WARMUP_MS` |

## Useful links

- [Project repository](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1)
- [PlatformIO installation](https://docs.platformio.org/en/latest/core/installation/index.html)
- [PlatformIO VS Code IDE guide](https://docs.platformio.org/en/latest/integration/ide/vscode.html)
- [Meshtastic documentation](https://meshtastic.org/docs/)
- [Meshtastic firmware build documentation](https://meshtastic.org/docs/development/firmware/build/)
- [RAK WisBlock RAK11310 product page](https://store.rakwireless.com/products/rak11310-wisblock-lpwan-module)