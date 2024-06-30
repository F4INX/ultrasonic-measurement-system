# Ultrasonic water tank measurement system

This system measures the level of a water tank and displays it on a lcd panel.

The following schematic shows the principle. In the control box, a push button and a 9V battery powers the main board only when needed. A short press triggers the measurement mode while a longer press triggers the calibration mode which allows to program the empty level measurement distance. The main board, in its protective case, performs the measurements. Measurement and control information is sent to the LCD of the first box through I2C wires.

![](N:\hadrien\CLOUD\Electronique\Réalisations\2024-Hauteur-cuve-ultrasons\schematics\wiring.svg)


