// passive-lipo-balancer-nano

// OLED
#include "oled.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


const float voltage_cut_off = 3.00;
const float voltage_storage = 3.8;

const float cali_Cell1 = 1.008;
const float cali_Cell2 = 0.997;
const float cali_Cell3 = 1;

const float allowable_error = 0.005;  //[V]

const uint32_t cycle = 1000;  // [ms]

const float R1 = 100000;
const float R2 = 8200;
const float voltage_division_ratio = R2 / (R2 + R1);

const int SW1 = 8;

const int Sink_Cell1 = 2;
const int Sink_Cell2 = 3;
const int Sink_Cell3 = 4;

const int V_Cell1_PIN = A0;
const int V_Cell2_PIN = A1;
const int V_Cell3_PIN = A2;

float voltage_cell[] = { 0, 0, 0 };

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // Serial Port
  Serial.begin(9600);

  // pinMode
  analogReference(INTERNAL);  // 1V1

  pinMode(SW1, INPUT_PULLUP);

  pinMode(Sink_Cell1, OUTPUT);
  pinMode(Sink_Cell2, OUTPUT);
  pinMode(Sink_Cell3, OUTPUT);

  pinMode(V_Cell1_PIN, INPUT);
  pinMode(V_Cell2_PIN, INPUT);
  pinMode(V_Cell3_PIN, INPUT);

  pinMode(LED_BUILTIN, OUTPUT);

  // setup
  oled_setup();
}

void loop() {
  uint32_t preMillis = millis();
  float V_Cell1, V_Cell2, V_Cell3;

  // Ready
  digitalWrite(Sink_Cell1, LOW);
  digitalWrite(Sink_Cell2, LOW);
  digitalWrite(Sink_Cell3, LOW);
  delay(1);  // TLP241A turn-off.max is "1ms"

  // Voltage check
  V_Cell1 = avg_adc(V_Cell1_PIN);
  V_Cell2 = avg_adc(V_Cell2_PIN);
  V_Cell3 = avg_adc(V_Cell3_PIN);

  voltage_cell[0] = (mapf(V_Cell1, 0, 1023, 0, 1.1) / voltage_division_ratio) * cali_Cell1;
  voltage_cell[1] = (mapf(V_Cell2 - V_Cell1, 0, 1023, 0, 1.1) / voltage_division_ratio) * cali_Cell2;
  voltage_cell[2] = (mapf(V_Cell3 - V_Cell2, 0, 1023, 0, 1.1) / voltage_division_ratio) * cali_Cell3;

  serial_handle();
  oled_handle();

  // Mode choose & run discharge
  if (digitalRead(SW1) == HIGH)
    Storage_discharge();
  else
    Balance_discharge();

  // Wait
  while ((millis() - preMillis) < cycle) {
    //Serial.println((millis() - preMillis));
  }
}

void serial_handle() {
  if (digitalRead(SW1) == HIGH)
    Serial.print("Storage mode ");
  else
    Serial.print("Balance mode ");
  String info;
  info = "V_Cell1:" + String(voltage_cell[0], 3) + "V ";
  Serial.print(info);
  info = "V_Cell2:" + String(voltage_cell[1], 3) + "V ";
  Serial.print(info);
  info = "V_Cell3:" + String(voltage_cell[2], 3) + "V";
  Serial.println(info);
}

float mapf(float x, float in_min, float in_max,
           float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min)
           / (in_max - in_min)
         + out_min;
}

float avg_adc(uint8_t analogPin) {
  uint32_t sum = 0;
  for (int i = 0; i < 1000; i++) {
    sum += analogRead(analogPin);
    delayMicroseconds(100);
  }
  return (float)sum / 1000;
}