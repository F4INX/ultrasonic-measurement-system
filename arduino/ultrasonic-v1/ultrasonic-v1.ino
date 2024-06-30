/* Needs MCP9808 by Jack Christensen v1.2.0. */
#include <MCP9808.h>

const int TX_A = 14;
const int TX_B = 15;
const int RX   = A2;
const int TRIG = 17;

MCP9808 tempSensor;

void setup() {
  Serial.begin(9600);
  pinMode(TX_A, OUTPUT);
  pinMode(TX_B, OUTPUT);
  pinMode(TRIG, OUTPUT);
  tempSensor.begin();
}

void loop() {
  /* Temperature */
  float temperature = 25;
  if (tempSensor.read() == 0) {
    temperature = tempSensor.tAmbient / 16.0;
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C.");
  }
  else {
    Serial.println("Can't read temperature, defaults to ");
    Serial.print(temperature);
    Serial.println("°C.");
  }
  /* Speed of sound */
  float speed = 331.3 * sqrt(1 + temperature/273.15);
  Serial.print("Speed of sound: ");
  Serial.print(speed);
  Serial.println(" m/s.");
  /* Measurement */
  Serial.print("Start.\n");
  unsigned long start = micros();
  digitalWrite(TRIG, 1);
  digitalWrite(TRIG, 0);
  for (int i = 0; i < 4; i++) {
    digitalWrite(TX_A, 1);
    digitalWrite(TX_B, 0);
    delayMicroseconds(7);  // Adjust until 40 kHz. FIXME.
    digitalWrite(TX_A, 0);
    digitalWrite(TX_B, 1);
    delayMicroseconds(7);  // Adjust until 40 kHz. FIXME.
  }
  digitalWrite(TX_A, 0);
  digitalWrite(TX_B, 0);
  int max_rx = 0;
  unsigned long max_at = 0;
  int max_i = 0;
  const int blind_zone = 2000;
  for (int i = 0; i < 5000; i++) {
    auto rx_at = micros() - start;
    auto rx = analogRead(RX) - 512;
    auto rx_abs = abs(rx);
    if ((rx_at > blind_zone) && (rx_abs > max_rx)) {
      max_rx = rx_abs;
      max_at = rx_at;
      max_i = i;
    }
  }
  Serial.print("Max received: ");
  Serial.print(max_rx);
  Serial.print(" at ");
  Serial.print(max_at * speed / 2E6);  // µs + round-trip
  Serial.print(" m (");
  Serial.print(max_i);
  Serial.print(", ");
  Serial.print(max_at);
  Serial.println(" µs).");
}
