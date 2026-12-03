# ESP32 Motion Sensor Node

Challenge project for the Internet of Things course at Politecnico di Milano. The project implements an energy-efficient ESP32 motion sensor node that sends its readings via ESP-NOW, developed in C++ and simulated on Wokwi. The repository contains the firmware, the circuits, the power measurements and the challenge report.

---

## Overview

The goal of this project was to design a duty-cycled motion sensor node for smart home lighting and estimate its energy consumption and battery lifetime. On every wakeup the node reads a PIR motion sensor and a photoresistor, transmits the readings to a sink via ESP-NOW and enters deep sleep, giving a battery lifetime of about 56 hours for the baseline version.

The improved version turns on Wi-Fi only when the sensed state changes and lowers the transmission power, reducing the energy per cycle by about 49% and roughly doubling the battery lifetime (about 111 hours).

---

## Project Structure

- `ESP32/`: Contains the firmware, the Wokwi circuits and the power measurements.
  - `BaseVersion/`: Contains the baseline version of the node.
    - `main.ino`: Reads the sensors, transmits via ESP-NOW on every cycle and enters deep sleep, logging the duration of each phase.
    - `diagram.json`: Wokwi circuit with the ESP32 DevKit v1, the PIR motion sensor and the photoresistor.
  - `ImprovedVersion/`: Contains the energy-optimized version of the node.
    - `mainImproved.ino`: Transmits only when the sensed state changes, with a reduced transmission power.
    - `diagram.json`: Wokwi circuit of the improved version.
  - `Input/`: Contains the power measurements used for the energy estimation (`deep_sleep.csv`, `sender.csv`, `sensor-read.csv`).
- `Deliverables/`: Contains the challenge report.

---

## How to Run

1. Open the Wokwi simulation of the [baseline version](https://wokwi.com/projects/459833599042593793) or of the [improved version](https://wokwi.com/projects/459832903811435521).
2. Start the simulation.
3. Follow the serial monitor to see the sensor readings, the transmission status and the duration of each phase.

To run your own copy, create a new ESP32 project on [Wokwi](https://wokwi.com) and replace the default sketch and `diagram.json` with the files of the chosen version.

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

This project is released under the [MIT License](LICENSE).

---

## Notes

This project was developed as part of the Internet of Things course at Politecnico di Milano. The code and report are provided for educational purposes.

---

## Acknowledgements

This project was developed in collaboration with Gabriele Clara Di Gioacchino.
