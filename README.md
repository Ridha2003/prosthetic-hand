# EMG-controlled prosthetic hand

**Research internship, Mediterranean Institute of Technology (MedTech), summer 2025.** Ahmed Ridha Melayah

A 3D-printed, tendon-driven prosthetic hand controlled by forearm muscle activity. An EMG sensor
picks up the muscle signal, an Arduino Nano filters and calibrates it per user, and servo motors
pull the finger tendons. Force sensors in the fingertips and vibration motors on the forearm are designed
in to give grip feedback.

<p align="center">
  <img src="docs/hand_photo.jpg" width="38%" alt="The assembled prosthetic hand and forearm">
  &nbsp;
  <a href="docs/videos/emg_hand_demo.mp4"><img src="docs/videos/emg_hand_demo.gif" width="38%" alt="Demo video: the hand driven by EMG electrodes on the forearm (click for the full video)"></a>
</p>
<p align="center"><sub>Left: the assembled hand. Right: demo video, the hand driven by EMG electrodes on the forearm (click for the full video).</sub></p>

## Power budget

<p align="center">
  <img src="docs/power_tree.jpg" width="70%" alt="Power distribution budget">
</p>

## System

| block | parts |
|---|---|
| Sensing | Muscle Sensor v3 / MyoWare EMG module, 3 FSR force sensors in the fingertips |
| Control | Arduino Nano, PCA9685 16-channel PWM servo driver (I2C) |
| Actuation | 6 servos on the PCA9685 (5 in the current finger test firmware) |
| Feedback | 3 coin vibration motors driven by S8050 transistors with 1N4007 flyback diodes |
| Power | 11.1 V LiPo → XL4015 buck (6 V, 1.8 A for the servos), MT3608 boost (9 V) + ICL7660 for the EMG's ±9 V, AMS1117 5 V / 3.3 V for logic and haptics |
| Mechanics | 3D-printed (PLA) hand, palm, fingers, wrist and forearm, based on the open-source [InMoov](https://inmoov.fr/) hand |

The power budget (above) gives 15.86 W in, 12.32 W delivered, 77.65 % overall efficiency. Full schematic:
[`hardware/schematic/prosthetic_hand_schematic.pdf`](hardware/schematic/prosthetic_hand_schematic.pdf)
(KiCad 9 sources alongside). Bill of materials: [`docs/BOM.xlsx`](docs/BOM.xlsx), about 530 TND.

🎥 **Demo video:** EMG sensor test, in the [v1.0 release](https://github.com/Ridha2003/prosthetic-hand/releases/tag/v1.0).

## EMG signal processing

[`firmware/emg_muscle_sensor`](firmware/emg_muscle_sensor/emg_muscle_sensor.ino) turns the raw muscle
signal into a clean on/off and a proportional 0-1 grip level:

- **Fixed 500 Hz sampling** on a `micros()` deadline, with 4× oversampling to cut ADC noise.
- **Exponential smoothing** (α = 0.15, about 12 Hz, ~15 ms lag).
- **Per-user calibration** at start-up or on `c`: 2 s relaxed sets the baseline (mean + 3σ), 2 s of maximum
  contraction sets the MVC. The grip level is normalised between the two.
- **Hysteresis and debounce**: on at 30 % of the MVC range, off at 18 %, 40 ms debounce, so the hand does
  not chatter around the threshold.
- **Clipping detection**: 50 ms of sustained ADC saturation flags that the sensor gain is set too high,
  while single spikes are ignored.
- Output formatted for the Arduino Serial Plotter (signal, threshold, active, clipping) at 100 Hz.

## Firmware

| sketch | purpose |
|---|---|
| [`emg_muscle_sensor`](firmware/emg_muscle_sensor) | EMG acquisition, calibration and activation detection (above) |
| [`hand_motor_test`](firmware/hand_motor_test) | 5-finger servo test: automatic close/open cycle per finger then all together, with smooth ramps; serial commands `o` / `f` / `1`-`5` / `a` |
| [`single_motor_test`](firmware/single_motor_test) | one servo: continuous sweep, or type an angle (0-180) to hold it |
| [`emg_test`](firmware/emg_test) | first EMG bring-up: raw reading with a moving-average filter |

Open any `.ino` in the Arduino IDE (board: Arduino Nano). The motor tests drive the servos directly
from pins D4, D7, D8, D9 and D10.

## Software architecture

[`docs/software_architecture.drawio`](docs/software_architecture.drawio) (open in
[diagrams.net](https://app.diagrams.net/)) plans four layers: a GUI with live EMG graphs and a manual
control panel, application logic (event manager), signal processing (EMG preprocessor, command mapper,
feedback), and a hardware abstraction layer (serial manager, EMG reader, servo controller).

## Credits

The printed mechanics follow the [InMoov](https://inmoov.fr/) hand and forearm by Gaël Langevin
(CC BY-NC). The STL files are not redistributed here; download them from the InMoov site.
