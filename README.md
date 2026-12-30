# AutoTargetMissileSystem

This project demonstrates a DIY Arduino Auto Target Missile Launcher inspired by radar-based defense systems. An ultrasonic sensor mounted on a rotating servo scans the surrounding area like a radar system. When an object is detected within the defined distance, the launcher automatically rotates toward the target, raises the launcher arm, and activates the ignition module.

This project is designed for educational and demonstration purposes related to Arduino programming, robotics, automation, and sensor systems.

## Main Features

- Demonstrates expansion of gases
- Automatic target detection
- Servo controlled launching system
- Ignition system
- Arduino based aiming system

## Components Used

- Arduino Uno
- Ultrasonic sensor (HC-SR04)
- 3 x Servo motors (SG90)
- Ignition coil / High Voltage Module (5V to 5kV)
- Relay module
- 5V power supply
- Jumper wires
- Breadboard
- Other things:
  - Syringe (for missile)
  - Wooden sticks to raise the platform
  - Strong, stable wooden base
  - Round plate (cardboard will work)
  - Ice cream sticks (avoid if possible)
  - Butane gas / any flammable gas (lighter gas will work)

## Wiring

| Component         | Arduino Pin |
|-------------------|-------------|
| Ultrasonic Echo   | 2           |
| Ultrasonic Trig   | 3           |
| Ignition Output   | 4           |
| Rotary Servo      | 9           |
| Arm Up/Down Servo | 10          |
| Radar Servo       | 11          |

> **Note:** You can change the pins if your Arduino pins are damaged. Remember to change them in the code as well.

## System Operation

1. The system powers on and moves all servos to their initial positions.
2. The radar servo rotates the ultrasonic sensor from 0° to 180°, scanning the environment.
3. Distance readings are filtered to remove noise. (Change lines 49 and 50 in the code to change the distance.)
4. If an object is detected within the set range, the system identifies it as a target.
5. The launcher rotates toward the detected direction.
6. The launcher arm moves upward to the firing position.
7. The ignition output activates briefly to launch the projectile.
8. The system has a cooldown of 1000 ms, after which it resets. (Change line 52 to alter the cooldown period.)

> **Note:** To force reset the system, press the red button on your Arduino Uno.

## Safety

This launcher fires automatically and uses flammable gas and high voltage. Run it only with adult supervision, outdoors or in a well-ventilated area, with eye protection, and keep people and animals out of its entire range. Disconnect power before touching it.

## Author

This project was made as a physics model by Atharva Rastogi and Aryavansh Mahajan.

## Credits

This is a personalised version of the AutoTarget Missile Launching System by Amith Wijekoon, Automation & Electrical Engineering Specialist and creator of the AmithLabs YouTube channel.
