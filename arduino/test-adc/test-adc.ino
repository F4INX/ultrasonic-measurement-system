const int TX_A = 14;
const int TX_B = 15;
const int RX   = A2;
const int TRIG = 17;

const int rx_len = 1000;
const int rx_dec = 2;
int rx_min[rx_len];
int rx_max[rx_len];

void setup() {
  /* Setup */
  // Serial.begin(9600);
  Serial.begin(115200);
  pinMode(TX_A, OUTPUT);
  pinMode(TX_B, OUTPUT);
  pinMode(TRIG, OUTPUT);
  /* ADC config */
  ADC0.CTRLA = ADC_RESSEL_bm | ADC_FREERUN_bm | ADC_ENABLE_bm;  /* Datasheet full speed only at 8 bits. */
  ADC0.CTRLB = 0;
  ADC0.CTRLC = ADC_SAMPCAP_bm | VDD | ADC_PRESC_DIV16_gc;       /* ADC clock between 50-1500 kHz, CPU at 16 MHz. */
  ADC0.MUXPOS = 1;  /* Arduino A2 is microcontroller number 1. */
  ADC0.COMMAND |= ADC_STCONV_bm;
  /* Measurement */
  unsigned long start = micros();
  digitalWrite(TRIG, 1);
  digitalWrite(TRIG, 0);
  for (int i = 0; i < 50; i++) {
    digitalWrite(TX_A, 1);
    digitalWrite(TX_B, 0);
    delayMicroseconds(7);  // Adjust until 40 kHz
    digitalWrite(TX_A, 0);
    digitalWrite(TX_B, 1);
    delayMicroseconds(7);  // Adjust until 40 kHz
  }
  digitalWrite(TX_A, 0);
  digitalWrite(TX_B, 0);
  long begin = micros();
  for (int i = 0; i < rx_len; i++) {
    /* Max of 8 samples */
    /* First sample */
    while (!(ADC0.INTFLAGS & ADC_RESRDY_bm)) {
      // Wait
    }
    int rx = ((ADC0.RESH << 8) | ADC0.RESL) - 128;
    rx_min[i] = rx;
    rx_max[i] = rx;
    /* Following samples */
    for (int j = 1; j < rx_dec; j++) {
      while (!(ADC0.INTFLAGS & ADC_RESRDY_bm)) {
        // Wait
      }
      int rx = ((ADC0.RESH << 8) | ADC0.RESL) - 128;
      rx_min[i] = min(rx_min[i], rx);
      rx_max[i] = max(rx_max[i], rx);
    }
  }
  long end = micros();
  Serial.print("# ");
  Serial.println(end - begin);
  for (int i = 0; i < rx_len; i++) {
    Serial.print(rx_min[i]);
    Serial.print(";");
    Serial.println(rx_max[i]);
  }
  // int rx_at = 0;
  // int rx_max = abs(rx[0]);
  // for (int i = 1; i < rx_len; i++) {
  //   if (abs(rx[i]) > rx_max) {
  //     rx_at = i;
  //     rx_max = abs(rx[i]);
  //   }
  // }
  // Serial.print("rx_max ");
  // Serial.print(rx_max);
  // Serial.print(" at ");
  // Serial.println(rx_at);
  // Serial.print("Receive done in ");
  // Serial.print(end - begin);
  // Serial.println(" µs.");
  // delay(1000);
}

void loop() {
}
