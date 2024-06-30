/* Arduino base libraries */
#include <EEPROM.h>
/* Needs MCP9808 by Jack Christensen v1.2.0. */
#include <MCP9808.h>
/* Needs LiquidCrystal I2C v1.1.2. */
#include <LiquidCrystal_I2C.h>

const int TX_A = 14;
const int TX_B = 15;
const int RX   = A2;
const int TRIG = 17;  // Dedicated output for scope triggering.

MCP9808 tempSensor;

struct EEPROM_Data {
  float cal_dist = 0;
};
EEPROM_Data eeprom_data;

const int cols = 20;
const int rows = 4;
LiquidCrystal_I2C lcd(0x27, cols, rows);  // Set the LCD address to 0x27 for a 20 chars and 4 line.

void setup() {
  /* Serial */
  Serial.begin(9600);
  /* IO */
  pinMode(TX_A, OUTPUT);
  pinMode(TX_B, OUTPUT);
  pinMode(TRIG, OUTPUT);
  /* Temperature */
  tempSensor.begin();
  /* ADC config */
  ADC0.CTRLA = ADC_RESSEL_bm | ADC_FREERUN_bm | ADC_ENABLE_bm;  /* Datasheet full speed only at 8 bits. */
  ADC0.CTRLB = 0;
  ADC0.CTRLC = ADC_SAMPCAP_bm | VDD | ADC_PRESC_DIV16_gc;       /* ADC clock between 50-1500 kHz, CPU at 16 MHz. */
  ADC0.MUXPOS = 1;  /* Arduino A2 is microcontroller number 1. */
  ADC0.COMMAND |= ADC_STCONV_bm;
  /* EEPROM data */
  EEPROM.get(0, eeprom_data);
  /* LCD config */
  lcd.init();
  lcd.backlight();
}

int n = 0;

void loop() {
  /* Temperature */
  float temperature = 25;
  if (tempSensor.read() == 0) {
    temperature = tempSensor.tAmbient / 16.0;
    Serial.print("temperature: ");
    Serial.println(temperature);
  }
  else {
    Serial.println("error: can't read temperature, default value");
    Serial.print("temperature: ");
    Serial.println(temperature);
  }
  /* Speed of sound */
  float speed = 331.3 * sqrt(1 + temperature/273.15);
  Serial.print("sound_speed: ");
  Serial.println(speed);
  /* Measurement */
  // Serial.print("Start.\n");
  unsigned long start = micros();
  digitalWrite(TRIG, 1);
  digitalWrite(TRIG, 0);
  for (int i = 0; i < 20; i++) {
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
  for (int i = 0; i < 2000; i++) {
    while (!(ADC0.INTFLAGS & ADC_RESRDY_bm)) {
      // Wait
    }
    auto rx_at = micros() - start;
    auto rx = ADC0.RESL - 128;
    auto rx_abs = abs(rx);
    if ((rx_at > blind_zone) && (rx_abs > max_rx)) {
      max_rx = rx_abs;
      max_at = rx_at;
      max_i = i;
    }
  }
  /* If measurement mode (short press of ON button) */
  if (n < 5) {
    float dist = max_at * speed / 2E6;  // µs + round-trip;
    float height = eeprom_data.cal_dist - dist;
    /* Serial */
    Serial.print("dist: ");
    Serial.println(dist);
    Serial.print("height: ");
    Serial.println(height);
    Serial.print("max_rx: ");
    Serial.println(max_rx);
    Serial.print("max_i: ");
    Serial.println(max_i);
    Serial.print("max_at: ");
    Serial.println(max_at);
    Serial.println("");
    /* LCD */
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Hauteur : ");
    lcd.print(height);
  }
  /* Else, just before entering calibration mode */
  else if (n < 10) {
    float dist = max_at * speed / 2E6;  // µs + round-trip;
    float height = eeprom_data.cal_dist - dist;
    /* Serial */
    Serial.print("dist: ");
    Serial.println(dist);
    Serial.print("height: ");
    Serial.println(height);
    Serial.print("max_rx: ");
    Serial.println(max_rx);
    Serial.print("max_i: ");
    Serial.println(max_i);
    Serial.print("max_at: ");
    Serial.println(max_at);
    Serial.println("");
    /* LCD */
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Hauteur : ");
    lcd.print(height);
    lcd.setCursor(0, 1);
    lcd.print("Cal dans ");
    lcd.print(10 - n);
    lcd.print(" secondes");
  }
  /* Else, calibration mode (long press of ON button) */
  else {
    /* 2.0 to 0 step 0.05 and loop back after 0 */
    float cal_to_dist = 2.0 - 0.05 * ((n - 10) % (200 / 5 + 1));
    /* EEPROM */
    eeprom_data.cal_dist = cal_to_dist + max_at * speed / 2E6;  // µs + round-trip
    EEPROM.put(0, eeprom_data);
    /* Serial */
    Serial.print("cal-to-dist: ");
    Serial.println(cal_to_dist);
    Serial.print("cal-dist: ");
    Serial.println(eeprom_data.cal_dist);
    Serial.print("max_rx: ");
    Serial.println(max_rx);
    Serial.print("max_i: ");
    Serial.println(max_i);
    Serial.print("max_at: ");
    Serial.println(max_at);
    Serial.println("");
    /* LCD */
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Cal sur : ");
    lcd.print(cal_to_dist);
    lcd.print(" m");
    lcd.setCursor(0, 1);
    lcd.print("Cal dist : ");
    lcd.print(eeprom_data.cal_dist);
    lcd.print(" m");
  }
  /* Wait */
  delay(1000);
  n++;
}
