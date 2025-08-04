# Ultrasonic water tank measurement system

This system measures the level of a water tank and displays it on a lcd panel.

The following schematic shows the principle. In the control box, a push button and a 9V battery powers the main board only when needed. A short press triggers the measurement mode while a longer press triggers the calibration mode which allows to program the empty level measurement distance. The main board, in its protective case, performs the measurements. Measurement and control information is sent to the LCD of the first box through I2C wires.

<img src="schematics/wiring.svg" title="" alt="wiring.svg" data-align="center">

# Connections table

<table border="1">
  <tr>
    <th>Signal</th>
    <th>LCD</th>
    <th>Battery + Push button</th>
    <th>Color (RJ45 cable)</th>
    <th>Color (Box wire)</th>
    <th>Arduino</th>
  </tr>
  <tr>
    <td>Vbatt</td>
    <td></td>
    <td>Vbatt</td>
    <td>Blue solid</td>
    <td>White</td>
    <td>Vin</td>
  </tr>
  <tr>
    <td>Vcc</td>
    <td>Vcc</td>
    <td></td>
    <td>Blue white stripe</td>
    <td>Red</td>
    <td>+5V</td>
  </tr>
  <tr>
    <td>SCL</td>
    <td>SCL</td>
    <td></td>
    <td>Orange solid</td>
    <td>Yellow</td>
    <td>SCL/D19</td>
  </tr>
  <tr>
    <td>SDA</td>
    <td>SDA</td>
    <td></td>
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

# Pictures

## Tests of prototype

<img src="pictures/20231226_094341_compressed.jpg" title="" alt="20231226_094341_compressed.jpg" data-align="center">

<img src="pictures/20231226_094330_compressed.jpg" title="" alt="20231226_094330.jpg" data-align="center">

## Addition of the LCD

The initial prototype did not support LCD display and send the measurements on a serial link. The LCD was added thereafter.

<img src="pictures/20240405_135526.jpg" title="" alt="20240405_135526.jpg" data-align="center">

<img src="pictures/20240405_135557.jpg" title="" alt="20240405_135557.jpg" data-align="center">

<img src="pictures/20240405_135608.jpg" title="" alt="20240405_135608.jpg" data-align="center">

## Put into a box

<img src="pictures/20240405_160736.jpg" title="" alt="20240405_160736.jpg" data-align="center">

<img src="pictures/20240405_165144_unblurred.jpg" title="" alt="20240405_165144_unblurred.jpg" data-align="center">

## Installation

<img title="" src="pictures/20240406_151229.jpg" alt="20240406_151229.jpg" data-align="center">

<img title="" src="pictures/20240406_160819.jpg" alt="20240406_160819.jpg" data-align="center">

<img src="pictures/20240406_163359.jpg" title="" alt="20240406_163359.jpg" data-align="center">

<img src="pictures/20240406_162127.jpg" title="" alt="20240406_162127.jpg" data-align="center">

## Use demonstration

<img title="" src="pictures/20240406_182116.jpg" alt="20240406_182116.jpg" data-align="center">

<img title="" src="pictures/20240406_182123.jpg]" alt="20240406_182123.jpg]" data-align="center">
