# IoT-Based Water Flow Monitoring Using KiwisIoT

## About the Project

The **IoT-Based Water Flow Monitoring System** is designed to measure real-time water flow rate and total water consumption using an ESP8266 NodeMCU and a YF-S201 water flow sensor.

The YF-S201 sensor detects water movement through its internal rotor and Hall-effect sensor, generating electrical pulses based on the water flow. The ESP8266 processes these pulses to calculate the flow rate and accumulated water volume.

Using Wi-Fi connectivity, the ESP8266 sends the collected information to the KiwisIoT platform, allowing users to monitor water usage remotely through an online dashboard.

This project demonstrates how IoT technology can support smart water monitoring and consumption management.

## Features

- Real-time water flow rate monitoring.
- Total water consumption calculation.
- YF-S201 Hall-effect water flow sensor.
- Wireless data transmission using ESP8266.
- Remote monitoring through the KiwisIoT dashboard.
- Flow rate displayed in litres per minute (L/min).
- Total consumption displayed in litres (L).

## Hardware Components

| Component                 | Purpose                                 |
| ------------------------- | --------------------------------------- |
| ESP8266 NodeMCU           | Main controller and Wi-Fi communication |
| YF-S201 Water Flow Sensor | Measures water flow                     |
| Regulated Power Supply    | Powers the circuit                      |
| Connecting Wires          | Circuit connections                     |
| Water Pipe and Fittings   | Carries water through the sensor        |

## Software and Libraries

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library

## Circuit Connections

### YF-S201 Water Flow Sensor

| Sensor Pin | ESP8266 / Power Connection             |
| ---------- | -------------------------------------- |
| VCC        | Suitable 5V supply                     |
| GND        | Common GND                             |
| Signal     | D2 through a 3.3V-compatible interface |

**Important:** Verify the output circuit of your YF-S201 module. If the signal output is open-collector, use a suitable pull-up resistor to 3.3V. Never apply a 5V signal directly to an ESP8266 GPIO pin.

## KiwisIoT Dashboard Setup

1. Visit the [KiwisIoT platform](https://kiwisiot.in/login).
2. Sign in to your KiwisIoT account.
3. Create a new IoT project or device.
4. Configure two monitoring channels.
5. Copy the device Topic ID.
6. Add the Wi-Fi credentials and Topic ID to the Arduino program.
7. Upload the code to the ESP8266 NodeMCU.
8. Open the dashboard to monitor the water flow readings.

### Dashboard Channel Configuration

| Channel | Parameter               | Unit  |
| ------- | ----------------------- | ----- |
| 0       | Water Flow Rate         | L/min |
| 1       | Total Water Consumption | L     |

## How It Works

The YF-S201 water flow sensor generates electrical pulses when water passes through its internal rotor.

The ESP8266 NodeMCU receives these pulses through its D2 input using an interrupt function.

The controller calculates the flow rate using the pulse frequency. It also accumulates the pulses to estimate the total water volume.

The calculated values are transmitted to KiwisIoT through Wi-Fi.

The KiwisIoT dashboard displays the latest flow rate and total water consumption, making remote water usage monitoring possible.

The commonly used nominal calibration relationships are:

- Flow Rate (L/min) = Pulse Frequency (Hz) / 7.5
- Total Water Volume (L) = Total Pulses / 450

These are starting calibration values for a typical YF-S201 sensor. Actual readings may vary depending on the sensor, installation, pressure, and flow conditions. Calibration using a known water volume is recommended.

## Applications

- Household water consumption monitoring.
- Agricultural irrigation systems.
- Small-scale water distribution monitoring.
- Educational IoT projects.
- Smart water management demonstrations.
- Water flow monitoring in experimental systems.

## Future Improvements

- Add water leakage detection.
- Integrate water level sensors.
- Add automatic water valve control.
- Implement historical water consumption graphs.
- Add notifications for unusual flow conditions.
- Expand the system for multiple pipeline monitoring.

## Disclaimer

This project is an educational IoT water flow monitoring prototype. The YF-S201 measures water flow and estimates water volume; it does not measure water quality or determine whether water is safe for drinking.

Sensor readings depend on installation conditions and calibration. The nominal conversion factors should be verified before using the system for accurate consumption measurement.

## Project Tutorial

Read the complete project tutorial on Hackster.io:

[IoT-Based Water Flow Monitoring Using KiwisIoT](https://www.hackster.io/harispidy07/iot-based-water-flow-monitoring-using-kiwisiot-4e362d)

## Useful Links

- **KiwisIoT Website:** [https://kiwisiot.in/](https://kiwisiot.in/)
- **KiwisIoT Login:** [https://kiwisiot.in/login](https://kiwisiot.in/login)
- **ESP8266 Code Upload Guide:** [https://kiwisiot.in/blog/how-to-upload-code-in-esp8266-2](https://kiwisiot.in/blog/how-to-upload-code-in-esp8266-2)
- **KiwisIoT Example Projects:** [https://github.com/Kiwistron/KiwisIoT-Projects/](https://github.com/Kiwistron/KiwisIoT-Projects/)

---

**Developed using ESP8266 NodeMCU, YF-S201 Water Flow Sensor, and KiwisIoT.**

Explore more IoT projects and build your own connected monitoring applications with KiwisIoT!
