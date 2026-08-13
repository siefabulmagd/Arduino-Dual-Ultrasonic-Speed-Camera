# Arduino Ultrasonic Speed Camera

An Arduino-based **speed detection system** that uses two ultrasonic sensors to measure the speed of a moving object between two fixed points.

The project calculates the object's speed based on the **distance between the sensors** and the **time difference between detections**. The result is displayed on a 16×2 LCD, and a buzzer provides an alert when a high speed is detected.

## Hardware

* Arduino Uno
* 2 × Ultrasonic Sensors (HC-SR04)
* 16×2 LCD Display
* Buzzer
* Breadboard & jumper wires

## How It Works

The system uses two ultrasonic sensors placed at a known distance from each other.

1. **Sensor 1** detects the object and records the detection time.
2. **Sensor 2** detects the same object.
3. Arduino calculates the time difference between both detections.
4. The speed is calculated using:

```text
Speed = Distance / Time
```

5. The LCD displays the speed status.
6. If the speed exceeds the configured threshold, the buzzer is activated.

## LCD Output

**Startup:**

```text
Watch out!
Speed camera
```

**Normal speed:**

```text
NORMAL SPEED
```

**High speed:**

```text
HIGH SPEED
```

## Configuration

The distance between the sensors is currently set to **15 cm**:

```cpp
const float SENSOR_DISTANCE = 0.15;
```

Detection distance:

```cpp
const int DETECT_DIST = 20;
```

High-speed threshold:

```cpp
if (speed > 0.5)
```

These values can be adjusted depending on the physical setup and testing requirements.

## Pin Configuration

| Component     | Arduino Pin |
| ------------- | ----------: |
| LCD RS        |          12 |
| LCD EN        |          11 |
| LCD D4        |           5 |
| LCD D5        |           4 |
| LCD D6        |           3 |
| LCD D7        |           2 |
| Sensor 1 TRIG |           6 |
| Sensor 1 ECHO |           7 |
| Sensor 2 TRIG |           8 |
| Sensor 2 ECHO |           9 |
| Buzzer        |          10 |

## Serial Monitor

The project also sends sensor readings and calculated speed through the Serial Monitor at **9600 baud** for testing and debugging.

Example:

```text
D1: 15  D2: 32
Sensor 1 Triggered
Speed = 0.75 m/s
FAST OBJECT!
```

## Technologies

* Arduino Uno
* C/C++
* Ultrasonic Distance Sensors
* 16×2 LCD
* Serial Communication

## Future Improvements

* Add a camera for capturing detected vehicles
* Store speed measurements
* Add Wi-Fi connectivity
* Create a mobile monitoring interface
* Improve measurement accuracy
* Add real-time speed display

---

> **Note:** This project is designed for educational and experimental purposes.
