# ESP32-S3 Pinout Documentation

This document provides a comprehensive reference for the ESP32-S3 pinout, including GPIO functions, peripheral multiplexing, and power pins. The ESP32-S3 is a dual-core XTensa LX7 MCU with integrated Wi-Fi and Bluetooth 5 (LE).

## 1. Power and System Pins
These pins are essential for the operation of the SoC and the development board.

| Pin Name | Type | Description |
| :--- | :--- | :--- |
| **3V3** | Power | 3.3V Power Supply input/output. |
| **5V** | Power | 5V Power Supply (usually from USB VBUS). |
| **GND** | Ground | Common ground for the system. |
| **EN (CHIP_PU)** | Input | Chip Enable (High: On; Low: Off). Pulled high by default. |
| **IO0** | GPIO | Boot mode selection. High: Flash Boot; Low: Download Boot. |

## 2. GPIO Pin Mapping & Peripherals
The ESP32-S3 features 45 physical GPIOs (GPIO0 ~ GPIO21 and GPIO26 ~ GPIO48). Most pins support Matrix Multiplexing, allowing functions like UART, SPI, and I2C to be mapped to almost any GPIO.

| GPIO | Default / Primary Function | Analog Function | Features / Notes |
| :--- | :--- | :--- | :--- |
| **GPIO0** | Boot Button | ADC1_CH0 | Strapping pin (Pull low to enter flash mode). |
| **GPIO1** | GPIO | ADC1_CH1 | General Purpose. |
| **GPIO2** | GPIO | ADC1_CH2 | General Purpose. |
| **GPIO3** | GPIO | ADC1_CH3 | General Purpose. |
| **GPIO4** | GPIO | ADC1_CH4 | Support for Touch Sensor. |
| **GPIO5** | GPIO | ADC1_CH5 | Support for Touch Sensor. |
| **GPIO6** | GPIO | ADC1_CH6 | Support for Touch Sensor. |
| **GPIO7** | GPIO | ADC1_CH7 | Support for Touch Sensor. |
| **GPIO8** | GPIO | ADC1_CH8 | Support for Touch Sensor. |
| **GPIO9** | GPIO | ADC1_CH9 | Support for Touch Sensor. |
| **GPIO10** | GPIO | ADC1_CH10 | Support for Touch Sensor. |
| **GPIO11** | GPIO | ADC2_CH0 | Support for Touch Sensor. |
| **GPIO12** | GPIO | ADC2_CH1 | Support for Touch Sensor. |
| **GPIO13** | GPIO | ADC2_CH2 | Support for Touch Sensor. |
| **GPIO14** | GPIO | ADC2_CH3 | Support for Touch Sensor. |
| **GPIO15** | GPIO | ADC2_CH4 | XTAL_32K_P (32.768 kHz crystal). |
| **GPIO16** | GPIO | ADC2_CH5 | XTAL_32K_N (32.768 kHz crystal). |
| **GPIO17** | GPIO | ADC2_CH6 | General Purpose. |
| **GPIO18** | GPIO | ADC2_CH7 | General Purpose. |
| **GPIO19** | USB_D- | ADC2_CH8 | Native USB Controller (D-). |
| **GPIO20** | USB_D+ | ADC2_CH9 | Native USB Controller (D+). |
| **GPIO21** | GPIO | - | General Purpose. |
| **GPIO26** | GPIO | - | General Purpose. |
| **GPIO33** | GPIO | - | SPI / General Purpose. |
| **GPIO34** | GPIO | - | SPI / General Purpose. |
| **GPIO35** | GPIO | - | SPI / General Purpose. |
| **GPIO36** | GPIO | - | SPI / General Purpose. |
| **GPIO37** | GPIO | - | SPI / General Purpose. |
| **GPIO38** | GPIO | - | SPI / General Purpose. |
| **GPIO39** | MTCK | - | JTAG Debugging. |
| **GPIO40** | MTDO | - | JTAG Debugging. |
| **GPIO41** | MTDI | - | JTAG Debugging. |
| **GPIO42** | MTMS | - | JTAG Debugging. |
| **GPIO43** | U0TXD | - | UART0 Transmit (Default Console). |
| **GPIO44** | U0RXD | - | UART0 Receive (Default Console). |
| **GPIO45** | GPIO | - | VDD_SPI Voltage Strapping (3.3V or 1.8V). |
| **GPIO46** | GPIO | - | Strapping pin. |
| **GPIO47** | GPIO | - | General Purpose. |
| **GPIO48** | GPIO | - | RGB LED (on many dev kits). |

## 3. Dedicated Peripheral Support
While most GPIOs are flexible, the following are the hardware-optimized defaults for specific protocols:

### UART (Universal Asynchronous Receiver/Transmitter)
*   **UART0:** GPIO43 (TX), GPIO44 (RX) - Default for programming/serial monitor.
*   **UART1:** Can be mapped to any GPIO.
*   **UART2:** Can be mapped to any GPIO.

### I2C (Inter-Integrated Circuit)
*   Supports two I2C controllers.
*   **Common defaults:** GPIO8 (SDA), GPIO9 (SCL) or GPIO1 (SDA), GPIO2 (SCL).

### SPI (Serial Peripheral Interface)
*   **SPI0/SPI1:** Used internally for Flash and PSRAM.
*   **FSPI (SPI2):** GPIO12 (SCK), GPIO11 (MOSI), GPIO13 (MISO), GPIO10 (CS).
*   **HSPI (SPI3):** Can be mapped to any GPIO.

### Analog-to-Digital Converter (ADC)
*   **ADC1:** 10 channels (GPIO1 - GPIO10).
*   **ADC2:** 10 channels (GPIO11 - GPIO20).
*   *Note: Wi-Fi usage can interfere with ADC2 readings.*

## 4. Special Considerations
1.  **Strapping Pins:** GPIO0, GPIO3, GPIO45, and GPIO46 are used during boot to determine chip behavior. Avoid using these for critical inputs that might change state during power-on.
2.  **Native USB:** GPIO19 and GPIO20 provide direct access to the ESP32-S3's internal USB PHY for JTAG debugging and CDC Serial.
3.  **No DAC:** Unlike the standard ESP32, the ESP32-S3 does **not** have built-in Digital-to-Analog Converters (DAC).
