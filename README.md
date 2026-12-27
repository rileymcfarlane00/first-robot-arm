# first-robot-arm
the controller for my first attempt at a robotic arm

## Stepper control website

https://rileymcfarlane00.github.io/first-robot-arm/

Open it in Chrome or Edge on a computer, plug in the Arduino Uno and click Connect.

- `index.html` is the website. GitHub Pages publishes it again each time `main` changes.
- `stepper_control/stepper_control.ino` is the code for the Uno. The website shows the same code behind its Copy code button, so change both together.

Wiring: ULN2003 IN1 to IN4 go to Uno pins 8 to 11, + to 5V and - to GND.
