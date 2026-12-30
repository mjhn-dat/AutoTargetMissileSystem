# AutoTargetMissileSystem
This project demonstrates a DIY Arduino Auto Target Missile Launcher inspired by radar-based defense systems. An ultrasonic sensor mounted on a rotating servo scans the surrounding area like a radar system. When an object is detected within the defined distance, the launcher automatically rotates toward the target, raises the launcher arm, and activates the ignition module.

This project is designed for educational and demonstration purposes related to Arduino programming, robotics, automation, and sensor systems.

Main Features:\
    Demonstrates expansion of gases\
    Automatic target detection \
    Servo controlled launching system\ 
    Ignition system \
    Arduino based aiming system\     
Components used:\
    Arduino uno \
    Ultrasonic sensor(HC-SR04)\
    3xServo motors(SG90)\
    Ignition coil/ High Voltage Module(5V to 5kV)\
    Relay module\
    5v power supply\ 
    Jumper wires \
    Breadboard\
        Other Things:\
            Syring (for missile)\
            Wooden sticks to raise the platform\
            Strong, stable wooden base \
            Round plate, cardboard will work \
            Ice cream sticks (avoid if possible)\
            Butane gas / any flameable gas(lighter gas will work)\

Wiring:\
    Component           Arduino Pin\
    Ultrasonic Echo	     2\
    Ultrasonic Trig	     3\
    Ignition Output	     4\
    Rotary Servo	     9\
    Arm Up/Down Servo	10\
    Radar Servo	        11\
        NOTE:You can change the pin if your arduino pins are damaged, remember to change it in the code as well\
System Operation:\
    System powers on and moves all servos to their initial positions.\
The radar servo rotates the ultrasonic sensor from 0° to 180° scanning the environment.\
Distance readings are filtered to remove noise.(Change line 49 and 50 in the code to change the distance)\
If an object is detected within the set range, the system identifies it as a target.\
The launcher rotates toward the detected direction.\
The launcher arm moves upward to the firing position.\
The ignition output activates briefly to launch the projectile.\
The system is set for a cooldown of 1000ms after which it resets. (change line 52 to alter the cooldown period)\
    NOTE: To force reset the system, press the red button on your arduino uno\

Author:\
This project was made as a physics model by Atharva Rastogi and Aryavansh Mahajan\

Credits:\
This is a personalised version of the AutoTarget Missile Launching System by 'Amith Wijekoon Automation & Electrical Engineering Specialist Creator of the AmithLabs YouTube Channel'\
