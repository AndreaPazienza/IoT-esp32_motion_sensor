# ESP32 Motion Sensor Challenge

Challenge project for the Internet of Things course at Politecnico di Milano. The project addresses the design of a duty-cycled motion sensor node for smart home lighting on an ESP32, simulated on the Wokwi platform, that sends its readings to a sink via ESP-NOW. The repository contains the firmware, the circuits, the power measurements, and the challenge report.

---

## Overview

The goal of this project was to design an IoT sensor node and estimate its energy consumption and battery lifetime. On every wakeup the node reads a PIR motion sensor and a photoresistor, transmits the readings via ESP-NOW, and enters deep sleep, giving a battery lifetime of about 56 hours for the baseline version.  
The improved version turns on Wi-Fi only when the sensed state changes and lowers the transmission power, reducing the energy per cycle by about 49% and roughly doubling the battery lifetime (about 111 hours).

---

## Project Structure

- `ESP32/`: Contains the firmware, the Wokwi circuits, and the power measurements.
  - `BaseVersion/`: Contains the baseline version of the node.
    - `main.ino`: Firmware that reads the sensors, transmits via ESP-NOW on every cycle, and enters deep sleep, logging the duration of each phase.
    - `diagram.json`: Wokwi circuit with the ESP32 DevKit v1, the PIR motion sensor, and the photoresistor.
  - `ImprovedVersion/`: Contains the energy-optimized version of the node.
    - `mainImproved.ino`: Firmware that transmits only when the sensed state changes and uses a reduced transmission power.
    - `diagram.json`: Wokwi circuit used for the improved version.
  - `Input/`: Contains the power measurements used for the energy estimation (`deep_sleep.csv`, `sender.csv`, `sensor-read.csv`).
- `Deliverables/`: Contains the project report.

---

## How to Run the Project

1. Open [Wokwi](https://wokwi.com) and create a new ESP32 project.
2. Replace the default sketch with `main.ino` (or `mainImproved.ino`) and the default `diagram.json` with the one in the same folder.
3. Start the simulation and follow the serial monitor to see the sensor readings, the transmission status, and the duration of each phase.

---

## Documentation

- [Challenge report](Deliverables/Report.pdf)

---

## Technologies

- C++ (Arduino framework)
- ESP32
- ESP-NOW
- Wokwi

---

## License

This project is released under the MIT License.

---

## Notes

This project was developed as part of a university course in the Internet of Things. The code and report are provided for educational purposes.

---

## Acknowledgements

This project was developed in collaboration with Gabriele Clara Di Gioacchino.
