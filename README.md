# Industrial Environmental Monitoring and Timestamp-Based Data Logging System

**ARM7 LPC2148 | Embedded C | LM35 | ADC | RTC | LCD | Keypad | UART**

## Table of Contents

- [Project Overview](#project-overview)
- [Aim and Objectives](#aim-and-objectives)
- [Key Features](#key-features)
- [System Block Diagram](#system-block-diagram)
- [Hardware Requirements](#hardware-requirements)
- [Complete Pin Map](#complete-pin-map)
- [Peripheral Connections](#peripheral-connections)
- [Software Requirements](#software-requirements)
- [Firmware Architecture](#firmware-architecture)
- [Project Workflow](#project-workflow)
- [Temperature Measurement Principle](#temperature-measurement-principle)
- [RTC and Timestamp Generation](#rtc-and-timestamp-generation)
- [Interrupt-Driven Configuration](#interrupt-driven-configuration)
- [Threshold-Based Alert Mechanism](#threshold-based-alert-mechanism)
- [UART Data Reporting](#uart-data-reporting)
- [LCD Presentation](#lcd-presentation)
- [Keypad Menu Operations](#keypad-menu-operations)
- [Repository Structure](#repository-structure)
- [Build, Flash and Execution](#build-flash-and-execution)
- [Testing Checklist](#testing-checklist)
- [Industrial Applications](#industrial-applications)
- [Technical Skills Demonstrated](#technical-skills-demonstrated)
- [Future Enhancements](#future-enhancements)
- [Conclusion](#conclusion)

---

## Project Overview

The **Industrial Environmental Monitoring and Timestamp-Based Data Logging System** is an ARM7-based embedded application developed using the **LPC2148 microcontroller** and Embedded C.

The system continuously monitors ambient temperature using an LM35 temperature sensor connected to the microcontroller's ADC. The measured temperature, date and time are presented on a 16×2 LCD. Temperature and timestamp information can also be transmitted to a computer through UART0.

A configurable temperature threshold is used to identify over-temperature conditions. When the measured temperature exceeds the threshold, the system activates a buzzer and displays an alert. An external interrupt provides access to a keypad-based menu for editing RTC information and the temperature threshold.

## Aim and Objectives

**Aim:** To develop a microcontroller-based environmental monitoring system that measures temperature, associates readings with RTC date and time, and provides local and serial alerts.

**Objectives:**

- Measure ambient temperature using an LM35 sensor and the LPC2148 ADC.
- Display temperature, date, weekday and time on a 16×2 LCD.
- Maintain date and time information using the internal RTC.
- Transmit timestamp and temperature information through UART0.
- Generate a buzzer alert when the temperature exceeds a configurable threshold.
- Provide keypad-based options to edit RTC values and the temperature threshold.
- Use an external interrupt to request configuration mode.

## Key Features

| Monitoring | User interface and communication |
|---|---|
| LM35 temperature sensing | 16×2 LCD display |
| 10-bit ADC conversion | 4×4 matrix keypad |
| Internal RTC date and time | UART0 serial output |
| Configurable temperature threshold | Buzzer alert |
| External interrupt EINT1 | RTC and threshold editing menu |

## System Block Diagram

```text
             +------------------+
             |    LM35 Sensor   |
             +--------+---------+
                      |
                 Analog Output
                      |
                      v
             +------------------+
             |   LPC2148 ADC    |
             +--------+---------+
                      |
                      v
+-------------+   +------------------+   +-------------+
|  4x4 Keypad |-->|  LPC2148 ARM7    |-->|  16x2 LCD   |
+-------------+   |  Microcontroller |   +-------------+
                  |                  |
+-------------+   |                  |   +-------------+
| EINT1 Input |-->|                  |-->|   Buzzer    |
+-------------+   |                  |   +-------------+
                  |                  |
                  |                  |   +-------------+
                  +--------+---------+-->| UART0 / PC  |
                           |             +-------------+
                           v
                    +-------------+
                    | Internal RTC|
                    +-------------+
```

## Hardware Requirements

| Component | Function |
|---|---|
| LPC2148 development board | Main ARM7 microcontroller |
| LM35 temperature sensor | Measures ambient temperature |
| 16×2 LCD | Displays temperature, date and time |
| 4×4 matrix keypad | User input for configuration |
| Buzzer | Over-temperature indication |
| External switch/input | Requests configuration through EINT1 |
| USB-UART or compatible serial interface | Connects UART output to a computer |
| Power supply and connecting wires | Circuit power and interfacing |

## Complete Pin Map

The following pin assignments are taken from the supplied source-code definitions. Confirm the physical board wiring before connecting the peripherals.

| Peripheral | LPC2148 pin | Function |
|---|---|---|
| LM35 | P0.28 / AD0.1 | ADC channel 1 input |
| LCD data | P0.5–P0.12 | 8-bit data bus |
| LCD RS | P0.13 | Register Select |
| LCD EN | P0.14 | Enable |
| LCD RW | P0.15 | Read/Write |
| Keypad rows | P1.16–P1.19 | Row scanning |
| Keypad columns | P1.20–P1.23 | Column detection |
| UART0 TXD | P0.0 | Serial transmit |
| UART0 RXD | P0.1 | Serial receive |
| EINT1 | P0.3 | External interrupt input |
| Buzzer | P0.18 | Buzzer control output |

## Peripheral Connections

### LM35 Temperature Sensor

The LM35 provides an analog voltage proportional to temperature.

- Sensor output is connected to P0.28 / AD0.1.
- The firmware selects ADC channel CH1.
- The ADC conversion result is used to calculate the sensor voltage and temperature.

Check the sensor pinout and supply requirements for the exact LM35 package being used.

### 16×2 LCD

The LCD is configured in 8-bit mode.

- Data lines: P0.5 to P0.12.
- RS: P0.13.
- EN: P0.14.
- RW: P0.15.

The LCD displays the current time and temperature on the first row, and date and weekday on the second row.

### 4×4 Matrix Keypad

The keypad is connected to Port 1.

- Rows: P1.16, P1.17, P1.18 and P1.19.
- Columns: P1.20, P1.21, P1.22 and P1.23.

The firmware scans the rows and checks the column inputs to identify a pressed key.

### Buzzer

The buzzer control is assigned to P0.18. The firmware configures this pin as an output and activates it when the measured temperature is above the configured threshold.

Confirm the buzzer driver's electrical requirements and active polarity on the actual board.

### External Interrupt EINT1

P0.3 is configured for the EINT1 function. The interrupt service routine sets a configuration-request flag, which is checked by the main application loop.

### UART0

UART0 uses the LPC2148 serial pins:

- TXD0: P0.0.
- RXD0: P0.1.

The source defines a baud rate of 9600 with an 8-bit data format and one stop bit. Use a compatible USB-UART interface or the appropriate level converter for the connection.

**Important:** Do not connect RS-232 voltage levels directly to LPC2148 GPIO/UART pins. Use a suitable level converter when required.

## Software Requirements

| Tool / Technology | Purpose |
|---|---|
| Embedded C | Firmware development |
| Keil µVision | Source-code editing, project build and debugging |
| LPC2148 device support | Microcontroller register definitions and startup support |
| Flash Magic or compatible ISP tool | Programming the microcontroller |
| Serial terminal | Viewing UART-transmitted data |

## Firmware Architecture

The firmware is organized into peripheral-specific source and header files. The application uses direct LPC21xx register access and does not require an operating system.

| Module | Responsibility |
|---|---|
| `main.c` | Main application loop and temperature-threshold decision |
| `main_definitin.c` | Peripheral initialization, LCD/UART reporting, alert and configuration-menu handling |
| `adc.c / adc.h` | ADC initialization and conversion |
| `lm35.c / lm35.h` | LM35 voltage-to-temperature conversion |
| `rtc.c / rtc.h` | RTC initialization, date/time access and display |
| `lcd.c / lcd.h` | LCD initialization and display functions |
| `kpm.c / kpm.h` | Matrix keypad initialization and scanning |
| `uart.c / uart.h` | UART initialization and serial transmission/reception |
| `delay.c / delay.h` | Software delay routines |
| `pin_connect.c / pin_connect.h` | Pin-function configuration helper |
| `defines.h` | Common bit manipulation macros |
| `types.h` | User-defined data types |
| `*_defines.h` | Peripheral-specific register, pin and command definitions |

## Project Workflow

1. Initialize the RTC, LCD, UART0, ADC channel CH1, keypad and EINT1.
2. Configure the buzzer pin as an output.
3. Set the initial RTC date and time.
4. Read the analog output from the LM35 sensor through the ADC.
5. Convert the ADC reading into a temperature value in Celsius.
6. Compare the measured temperature with the configured threshold.
7. If the temperature exceeds the threshold, activate the buzzer and display/transmit an alert.
8. Otherwise, display normal monitoring information and transmit the timestamped reading through UART according to the firmware's reporting condition.
9. If EINT1 is triggered, enter the keypad-based configuration menu.
10. Resume normal monitoring after the user exits the menu.

## Temperature Measurement Principle

The LM35 sensor has a nominal output scale of **10 mV per °C**.

The firmware reads ADC channel CH1 and calculates the input voltage using:

```c
eAR = adcDVal * (3.3 / 1023);
```

The temperature in Celsius is calculated using:

```c
tDeg = eAR * 100;
```

Where:

- `adcDVal` is the 10-bit ADC result.
- `eAR` is the calculated analog input voltage.
- `tDeg` is the temperature in degrees Celsius.

The source code assumes a 3.3 V ADC reference. Actual measurement accuracy depends on the board's reference voltage, sensor wiring and calibration.

## RTC and Timestamp Generation

The LPC2148 internal RTC provides time and calendar information.

The firmware accesses the following RTC fields:

- `HOUR` – hour.
- `MIN` – minute.
- `SEC` – second.
- `DOM` – date of month.
- `MONTH` – month.
- `YEAR` – year.
- `DOW` – day of week.

The README date/time example has been updated to the current date and time (9 December 2026, 09:16 IST). The original source code assigns its own initial values at startup; update those values in the firmware separately if you want the hardware RTC to start at this date and time.

| Parameter | Initial value in source |
|---|---:|
| Time | 09:16:00 |
| Date | 09/12/2026 |
| Weekday | 4 |

These are illustrative README values, not a claim that the firmware source has been modified. The source-code defaults remain unchanged until you edit them in `rtc.c` or the relevant initialization code. The RTC prescaler assignments are commented out in the supplied `rtc.c`; verify the RTC clock configuration on the target board.

## Interrupt-Driven Configuration

The external interrupt EINT1 is used to request access to the configuration menu.

When EINT1 occurs:

1. The EINT1 interrupt service routine clears the interrupt flag.
2. It sets `rtc_config_requested` to 1.
3. The main loop detects the request.
4. The keypad menu is displayed.
5. The user can edit RTC information or the temperature threshold.
6. Selecting the exit option clears the configuration request and returns to normal monitoring.

## Threshold-Based Alert Mechanism

The default threshold in `main.c` is **35°C**.

The application compares the measured temperature (`tt`) with the threshold (`TT`):

```c
if (tt > TT)
{
    alert_info();
}
```

When the measured temperature is greater than the threshold:

- The buzzer output is activated.
- The LCD displays an over-temperature message.
- The current temperature and RTC timestamp are transmitted through UART.

The threshold can be edited using the keypad menu. The supplied `EDIT_TT()` routine limits the entered threshold to a maximum of 50.

## UART Data Reporting

UART0 is configured for 9600 baud, 8 data bits and 1 stop bit in the supplied definitions.

The firmware provides serial output for:

- Date and time.
- Temperature in Celsius.
- Over-temperature alerts.
- Configuration-menu events.

Normal monitoring information is transmitted when the RTC seconds field equals 59, with a delay before transmission. Alert information is handled through a separate UART routine.

Example format (illustrative):

```text
29/10/2026    15:37:59    32.00°C
Temp: 36.00°C @29/10/2026    15:38:01 -OVER TEMP!
***Main Menu Mode Activated***
***Time Editing Mode Activated***
***Exit From Editing Mode***
```

The above lines demonstrate the intended message format; they are not claimed as measured hardware output.

## LCD Presentation

The normal display is arranged as follows:

| LCD row | Information |
|---|---|
| Row 1 | Time (`HH:MM:SS`) and temperature |
| Row 2 | Date (`DD/MM/YYYY`) and weekday |

During an alert, the LCD displays an over-temperature message and the measured temperature alongside the configured threshold.

The configuration menu displays options for RTC editing and temperature-threshold editing.

## Keypad Menu Operations

The main menu provides the following options:

| Key | Operation |
|---|---|
| 1 | Edit RTC information |
| 2 | Edit temperature threshold |
| 3 | Exit configuration mode |

The RTC editing menu provides options for hour, minute, second, date, month, year, weekday and exit.

During numeric entry:

| Key | Operation |
|---|---|
| 0–9 | Enter numeric values |
| `*` | Clear the last entered digit |
| `#` | Confirm the entered value |

The source validates hour, minute, second, date and month ranges before updating the corresponding RTC fields.

## Repository Structure

The supplied archive contains the following source files:

```text
Industrial-Environmental-Monitoring/
│
├── README.md
│
├── main.c
├── main.h
├── main_definitin.c
│
├── adc.c
├── adc.h
├── adc_defines.h
│
├── lm35.c
├── lm35.h
│
├── rtc.c
├── rtc.h
├── rtc_defnes.h
│
├── lcd.c
├── lcd.h
├── lcd_defines.h
│
├── kpm.c
├── kpm.h
├── kpm_defines.h
│
├── uart.c
├── uart.h
├── uart_defines.h
│
├── delay.c
├── delay.h
│
├── pin_connect.c
├── pin_connect.h
│
├── defines.h
└── types.h
```

The filenames above preserve the names in the supplied archive, including `main_definitin.c` and `rtc_defnes.h`.

## Build, Flash and Execution

1. Open Keil µVision and create or open an LPC2148 target project.
2. Add the supplied C source files to the project.
3. Add the required LPC2148 startup file and configure the target device.
4. Ensure the header-file paths and device support are configured correctly.
5. Verify the oscillator, CPU clock and peripheral clock settings.
6. Build the project and resolve any build errors.
7. Generate the HEX file if required by the programming tool.
8. Connect the peripherals according to the pin map and board schematic.
9. Program the LPC2148 using Flash Magic or a compatible ISP method.
10. Open a serial terminal configured for 9600 baud, 8 data bits and 1 stop bit to inspect UART output.
11. Verify normal temperature display, threshold alert and keypad configuration.

**Note:** The supplied ZIP contains C source and header files only. A Keil project file, startup file, schematic and hardware-result photographs were not included in the archive.

## Testing Checklist

Use the following checklist when validating the project on the target board.

| Test ID | Test condition | Expected behaviour |
|---|---|---|
| TC01 | Power on | Peripheral initialization completes |
| TC02 | LM35 input changes | Temperature display responds |
| TC03 | RTC operation | Time and date are displayed |
| TC04 | Temperature below threshold | Normal monitoring is displayed |
| TC05 | Temperature above threshold | Buzzer and over-temperature alert activate |
| TC06 | UART connection | Serial information is received |
| TC07 | EINT1 activation | Configuration menu is requested |
| TC08 | RTC editing | Entered RTC fields are updated |
| TC09 | Threshold editing | New threshold is applied |
| TC10 | Exit configuration | Normal monitoring resumes |

Record actual results from your own hardware testing before marking these test cases as passed.

## Industrial Applications

Potential application areas include:

- Temperature monitoring in industrial control panels.
- Equipment-room and server-room temperature monitoring.
- Warehouse and storage-area environmental monitoring.
- Laboratory temperature observation.
- Local over-temperature warning systems.

These are possible application areas; the supplied source does not establish deployment in these environments.

## Technical Skills Demonstrated

| Area | Concepts |
|---|---|
| Embedded C | Modular programming, functions, macros and data types |
| ARM7 / LPC2148 | Register-level programming and peripheral configuration |
| ADC | Analog sensor interfacing and digital conversion |
| Sensor interfacing | LM35 temperature measurement |
| RTC | Date, time and weekday handling |
| GPIO | Pin direction and output control |
| LCD | 8-bit interfacing and display control |
| Keypad | Matrix scanning and numeric input |
| UART | Serial communication and formatted data transmission |
| Interrupts | EINT1 interrupt handling |
| Bit manipulation | Register configuration using bitwise operations |

## Future Enhancements

Possible future improvements include:

- Store temperature records in external EEPROM or an SD card.
- Add additional sensors for humidity, gas or other environmental parameters.
- Add configurable sampling and reporting intervals.
- Add RS-485 or CAN communication for industrial networking.
- Develop a PC-based dashboard for live monitoring and historical analysis.
- Add non-volatile storage for user-configured threshold values.

These are proposed enhancements and are not features confirmed in the supplied source code.

## Conclusion

The Industrial Environmental Monitoring and Timestamp-Based Data Logging System demonstrates an ARM7 LPC2148-based embedded application integrating temperature sensing, ADC conversion, RTC date/time handling, LCD display, keypad input, external interrupts, buzzer alerts and UART communication.

The project provides practical experience in Embedded C, microcontroller register programming, peripheral interfacing and basic monitoring-system design.
## Hardware Prototype

![LPC2148 Industrial Environmental Monitoring Prototype](assets/diagrams/prototype.jpeg)
