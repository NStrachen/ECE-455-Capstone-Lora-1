# Power System and PCB Documentation

ECE 455 – LoRa Data Logger, Group 1

## Overview

The custom PCB connects the RAK19001 WisBlock base board, external sensors, battery supply, and DC-DC converters. An LM2596 buck converter supplies 5 V to the RAK board through its USB-C port. An MT3608 boost converter supplies 16 V to the Y4000 sonde and SEN0657 weather sensor. The boost converter is switched on and off using WB_IO6 to reduce power consumption between sensor readings.



Three 10 W solar panels and a Genasun GV-5-Li-14.2V charge controller are used with a 12.8 V, 8 Ah LiFePO4 battery to supply power to the node.

## Files

| **File or folder** | **Description** |
| --- | --- |
| [Power_System_BOM_Final.xlsx](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/Power_System_BOM_Final.xlsx) | Bill of materials for the PCB, power system, and WisBlock components. |
| [455_PCB1.PrjPcb](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/455_PCB1.PrjPcb) | Altium project for the custom PCB. |
| [PCB1_Power_Switching_Circuit.SchDoc](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/PCB1_Power_Switching_Circuit.SchDoc) | Full schematic used to design the PCB. |
| [PCB2.PcbDoc](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/PCB2.PcbDoc) | Editable PCB layout. |
| [ECE455_PowerSwitchingV2_Jacob_Manor.zip](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/ECE455_PowerSwitchingV2_Jacob_Manor.zip) | Gerber and drill file package for PCB fabrication. Verify that this is the manufactured revision before ordering. |
| [Power_Switching_Circuit.SchDoc](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/Power_Switching_Circuit.SchDoc) | Simplified power switching schematic. |
| [RS485_Sensors_Circuit.SchDoc](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/RS485_Sensors_Circuit.SchDoc) | Simplified sensor interface schematic. |
| [Solar Charging Circuit Schematic.SchDoc](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/altium/Solar%20Charging%20Circuit%20Schematic.SchDoc) | Solar charging system wiring diagram. |
| [schematics/](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics) | PDF versions of the schematics and PCB layout for viewing without Altium. |
| [ltspice/](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/ltspice) | LTspice simulation files. |
| [photos/](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/photos) | Project hardware photographs. |

For firmware setup and other project information, see the [main project README](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/README.md). WisBlock datasheets are available in the [RAK Documentation folder](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/RAK%20Documentation).

## 1. PCB Manufacturing and Assembly

Open `455_PCB1.PrjPcb` in Altium Designer to view or modify the PCB project. To order another copy of the existing board, use the Gerber ZIP listed above with [JLCPCB](https://jlcpcb.com/) or another PCB manufacturer. Check the board outline, copper layers, and drill files in the manufacturer's preview before ordering. Use the original fabrication settings if available.



Use the [full schematic](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/Full_PCB_Schematic.pdf) and [PCB layout](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/PCB_Layout.pdf) when assembling the board.

### PCB components

| **Reference** | **Part** | **Package** | **Quantity** |
| ------------- | ------------------------------- | ----------- | ------------ |
| Q1 | FQP27P06 P-channel MOSFET | TO-220 | 1 |
| Q2 | IRLZ44N N-channel MOSFET | TO-220 | 1 |
| R1, R3 | 100 kΩ resistors | 0805 | 2 |
| R2 | 360 Ω resistor | 0805 | 1 |
| R4 | 4.7 kΩ resistor | 0805 | 1 |
| J1–J14 | Terminal blocks (not installed) | — | 0 |

The original PCB schematic specifies an IRFB3307ZPBF for Q2, but an IRLZ44N was used instead. Both use TO-220 packages. The original PCB design files were retained to match the manufactured board. The simplified schematics also use some different resistor and connector reference designators, so follow the full PCB schematic and layout for physical component placement.

1. Solder the four SMD resistors onto the PCB according to the reference designators in the layout.
2. Solder Q1 and Q2 in the correct orientation. Verify the gate, drain, and source pin assignments before soldering.
3. Solder the wires directly into the corresponding connector holes. The terminal blocks shown in the schematic were not populated. We used 22 AWG stranded hookup wire for the PCB connections.
4. Connect the buck converter, boost converter, RAK board, and sensors as described below. Keep the power source disconnected during wiring, and do not plug in the RAK board or sensors until the converter voltages have been checked.
5. Inspect the solder joints and use a multimeter to check for shorts between the power rails and GND before applying power.

## 2. PCB Connections

The connector labels on the [PCB layout](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/PCB_Layout.pdf) correspond to the following connections. Pin numbers are from the full PCB schematic; follow the silkscreen and check polarity rather than assuming a left-to-right pin order.

| **Connector** | **Connection** | **Pin 1** | **Pin 2** | **Pin 3** |
| ------------- | ------------------------------------- | ----------------------------- | ------------ | --------- |
| J1 | Solar charge controller load output | LOAD+ (battery-level voltage) | LOAD− | — |
| J2 | USB-C power cable to RAK19001 | +5 V | GND | — |
| J3 | LM2596 buck converter input | Vin+ | Vin− | — |
| J4 | LM2596 buck converter output | Vout+ | Vout− | — |
| J5 | RAK19001 power control | WB_IO6 | GND | — |
| J6 | MT3608 boost converter input | Vin+ | Vin− | — |
| J7 | MT3608 boost converter output | Vout+ | Vout− | — |
| J8 | RAK5802 RS485 adapter | RS485-B | RS485-A | GND |
| J9 | Y4000 sonde data | RS485-A | RS485-B | — |
| J10 | SEN0657 weather sensor data | RS485-A | RS485-B | — |
| J11 | Y4000 sonde power | +16 V | GND | — |
| J12 | SEN0657 weather sensor power | +16 V | GND | — |
| J13 | DS18B20 temperature string | Data | 3.3 V | GND |
| J14 | RAK19001 temperature string interface | WB_IO3 | 3.3 V supply | — |

### RAK19001 and RAK5802 connections

- Install the RAK11310 core module in the CPU slot, RAK5802 in IO Slot A, RAK12002 in Sensor Slot A, and RAK12501 in Sensor Slot E. Connect the LoRa and GPS antennas before powering the board.
- Connect J5 to IO6 and GND on the RAK19001 headers.
- Connect J14 to IO3 and the 3.3 V supply. The intended switched supply is 3V3_S, controlled by WB_IO2. The final PCB schematic labels this connection as 3.3 V, and the physical rail used on the prototype should be confirmed. The GPS module also uses 3V3_S, so keep that in mind when changing power control in the firmware.
- Connect J8 to the RAK5802 screwless terminals: B to terminal 1, A to terminal 2, and GND to terminal 3. The PWR terminal is not used to supply the 16 V sensors.
- Keep all PCB, converter, RAK, and sensor grounds connected through the load-side ground network shown in the full schematic.

### USB-C power cable

A USB-A to USB-C power-only cable was cut in half. The power and ground wires on the USB-C half were soldered directly to +5 V and GND at J2. The USB-C plug connects to the RAK19001.



Identify the power and ground conductors with a multimeter rather than relying only on wire color. Verify 5 V and correct polarity before plugging in the cable. A separate data-capable USB cable is needed for flashing the firmware or communicating with the board from a computer. Unplug the modified power cable before connecting the data cable.



**Do not connect the 12.8 V battery or the 16 V sensor supply directly to the RAK19001 or its GPIO pins.**

### External sensors

The Y4000 and SEN0657 share the RS485 A/B lines and receive power from the switched 16 V supply. Connect the data and power wires to J9/J11 and J10/J12, respectively. Confirm the wire colors and sensor pinouts using the sensor documentation before connecting them.



The temperature string uses 14 DS18B20 sensors on a shared OneWire data bus. Connect its data, supply, and ground wires to J13. R4 is the 4.7 kΩ pull-up resistor for this bus. The J13 holes are too small for the original temperature string wires; see Known Issues below.

## 3. Converter Setup and Testing

Use a current-limited bench supply for initial PCB testing, with the RAK board, solar charge controller, battery, and external sensors disconnected. The following is a recommended bring-up procedure for another team.

1. Check the board for shorts and confirm the converter input/output connections and polarity.
2. Apply 12.8 V to J1 using the bench supply. Adjust the buck converter potentiometer until J4 and J2 measure 5 V.
3. With the RAK board disconnected, apply a 3.3 V logic signal to J5 IO6, using the same ground as the PCB. This turns on Q2, which pulls the gate of Q1 low and supplies power to the boost converter.
4. Adjust the boost converter potentiometer until J7 measures 16 V.
5. Return the IO6 signal to 0 V. Verify that power to the boost converter input (J6) is switched off. Its output may take time to discharge.
6. Turn off the bench supply and remove the external GPIO test signal. Connect the RAK board and sensors, then power the system and verify the voltages under load.
7. Flash the modified firmware using the instructions in the main README. Verify that the sensor power is enabled during readings and disabled between readings. Check that the sensor data is received by the base station.

| **Test point** | **Expected value** |
| -------------- | ---------------------------------------------- |
| J1 | Battery-level voltage (12.8 V nominal) |
| J2 / J4 | 5 V |
| J5 IO6 | 0 V when idle, approximately 3.3 V when active |
| J6 | Battery-level voltage when enabled |
| J7 | 16 V when enabled |
| J13 supply | Approximately 3.3 V when powered |

These are expected design values. Verify them on the assembled board rather than treating them as recorded measurements.



See the [power switching schematic](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/Power_System_Circuit.pdf) and [sensor interface schematic](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/RS485_Sensor_Circuit.pdf) for simplified views of the circuits.

## 4. Solar Charging System

See the [solar charging circuit](https://github.com/pdstewart-max/ECE-455-Capstone-Lora-1/blob/power-system-documentation/hardware/power-system/schematics/Solar_Charging_Circuit.pdf) for the wiring diagram.



With the battery isolated and solar panels covered or otherwise isolated, make the following connections:

1. Connect one 15SQ045 Schottky blocking diode in series with the positive wire of each of the three 10 W solar panels. The banded end (cathode) faces the charge controller.
2. Join the three diode cathodes and connect them to PANEL+. Join the three panel negative wires and connect them to PANEL−. Do not join PANEL− directly to battery negative or the PCB ground.
3. Connect the 12.8 V, 8 Ah LiFePO4 battery to BATT+ and BATT− through the required battery protection. Verify that the battery charging specifications and BMS are compatible with the 14.2 V charge controller.
4. Connect LOAD+ and LOAD− to the positive and ground connections at J1 on the PCB.
5. Check all polarities and connections before energizing the system. Follow the controller manual for connection and operating requirements, including solar input limits and outdoor enclosure requirements.

## 5. Power Consumption

The node is idle for 29.5 minutes and consumes 0.32 W. The node is active for approximately 30 seconds to allow the sensors to warm up and take readings. During this time, power consumption increases to 1.7 W.



The original project documentation lists the following estimates:

| **Parameter** | **Value** |
| --------------------------------------------- | ------------------------------- |
| Idle power | 0.32 W |
| Active power | 1.7 W |
| Idle time | 29.5 min |
| Active time | 30 sec |
| Average power | 0.3315 W |
| Battery capacity | 12.8 V, 8 Ah |
| Solar panels | Three 10 W panels angled at 70° |
| Estimated battery runtime without solar input | Approximately 13 days |

Based on these estimates, the battery and solar panels are expected to sustain continuous field operation. Further outdoor testing is needed to verify this.

## 6. Known Issues and Future Work

- The full PCB schematic shows the original Q2 part number. Use the IRLZ44N listed in the BOM for the assembled design.
- Terminal blocks were omitted and wires were soldered directly into their holes. Add strain relief to prevent damage to solder joints.
- The J13 holes are too small for the temperature string wires. Increase the finished hole sizes and adjust the pads as needed in a future PCB revision. For the current board, verify the actual prototype connection or use suitable smaller-gauge pigtails with insulated, strain-relieved splices rather than forcing wires through the holes.
- The solar panel blocking diodes were wired externally. A small PCB for these diodes would simplify wiring and make the connections more reliable.
- Waterproof housing and long-term field testing are still needed. The client planned to use a separate safety light, which was not part of this power system.
- Before ordering or modifying the board, verify the manufacturing ZIP, any custom Altium library dependencies, and the actual installed component specifications.