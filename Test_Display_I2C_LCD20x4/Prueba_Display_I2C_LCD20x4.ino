#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Dirección I2C típica del LCD: 0x27 o 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Inicializar I2C en el ESP32-S3 (pines SDA=8, SCL=9)
  Wire.begin(8, 9);

  // Inicializar pantalla
  lcd.init();
  lcd.backlight();

  // Mostrar mensaje
  lcd.setCursor(0, 0);   // Columna 0, fila 0
  lcd.print("Hola Mundo!");

  lcd.setCursor(0, 1);   // Columna 0, fila 1
  lcd.print("ESP32-S3 listo");
}

void loop() {
  // Nada en loop por ahora
}
