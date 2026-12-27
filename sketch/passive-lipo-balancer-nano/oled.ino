// OLED Display

void oled_setup() {
  // Wait for display
  delay(500);
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    //while (true) {};  // Don't proceed, loop forever
  }
  // Clear the buffer
  display.clearDisplay();
  display.display();
}

void oled_handle() {
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(0.8);

  String info;
  display.setCursor(0, 0);
  if (digitalRead(SW1) == HIGH)
    info = "Storage mode";
  else
    info = "Balance mode";
  display.println(info);

  display.setCursor(0, 8);
  info = "V_Cell1:" + String(voltage_cell[0], 3) + "V";
  display.println(info);
  display.setCursor(0, 16);
  info = "V_Cell2:" + String(voltage_cell[1], 3) + "V";
  display.println(info);
  display.setCursor(0, 24);
  info = "V_Cell3:" + String(voltage_cell[2], 3) + "V";
  display.println(info);

  display.display();
}
