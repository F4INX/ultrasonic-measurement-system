# Ultrasonic water tank measurement system

This system measures the level of a water tank and displays it on a lcd panel.

The following schematic shows the principle. In the control box, a push button and a 9V battery powers the main board only when needed. A short press triggers the measurement mode while a longer press triggers the calibration mode which allows to program the empty level measurement distance. The main board, in its protective case, performs the measurements. Measurement and control information is sent to the LCD of the first box through I2C wires.

![](N:\hadrien\CLOUD\Electronique\Réalisations\2024-Hauteur-cuve-ultrasons\schematics\wiring.svg)

# Connections table

<table border="1">
  <tr>
    <th>Signal</th>
    <th>LCD</th>
    <th>Battery+Push</th>
    <th>Color (RJ45 cable)</th>
    <th>Color (Box wire)</th>
    <th>Arduino</th>
  </tr>
  <tr>
    <td>Vbatt</td>
    <td>Vbatt</td>
    <td>Vbatt</td>
    <td>Blue solid</td>
    <td>White</td>
    <td>Vin</td>
  </tr>
  <tr>
    <td>Vcc</td>
    <td>Vcc</td>
    <td>Vcc</td>
    <td>Blue white stripe</td>
    <td>Red</td>
    <td>+5V</td>
  </tr>
  <tr>
    <td>SCL</td>
    <td>SCL</td>
    <td>SCL</td>
    <td>Orange solid</td>
    <td>Yellow</td>
    <td>SCL/D19</td>
  </tr>
  <tr>
    <td>SDA</td>
    <td>SDA</td>
    <td>SDA</td>
    <td>Green solid</td>
    <td>Green</td>
    <td>SDA/D18</td>
  </tr>
  <tr>
    <td rowspan="2">GND</td>
    <td rowspan="2">GND</td>
    <td rowspan="2">GND</td>
    <td>Orange white stripe</td>
    <td rowspan="2">Black</td>
    <td rowspan="2">GND</td>
  </tr>
  <tr>
    <!-- GND -->
    <!-- GND -->
    <!-- GND -->
    <td>Green white stripe</td>
    <!-- Black -->
    <!-- GND -->
  </tr>
  <tr>
    <td><i>Spare</i></td>
    <td></td>
    <td></td>
    <td>Brown</td>
    <td></td>
    <td></td>
  </tr>
  <tr>
    <td><i>Spare</i></td>
    <td></td>
    <td></td>
    <td>Brown white stripe</td>
    <td></td>
    <td></td>
  </tr>
</table>
