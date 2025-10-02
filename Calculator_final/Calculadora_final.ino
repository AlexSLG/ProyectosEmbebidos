#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inicialización del LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Variables de cálculo
double num1 = 0, num2 = 0, total = 0;
char operation = 0, button = 0;
bool altMode = false;

// Configuración del teclado
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

// Pines del teclado en ESP32-S3
byte rowPins[ROWS] = { 2, 3, 4, 5 };    // Filas
byte colPins[COLS] = { 6, 7, 10, 11 };  // Columnas

// Función para leer el teclado
char readKeypad() {
  for (int c = 0; c < COLS; c++) {
    pinMode(colPins[c], OUTPUT);
    digitalWrite(colPins[c], LOW);

    for (int r = 0; r < ROWS; r++) {
      pinMode(rowPins[r], INPUT_PULLUP);
      if (digitalRead(rowPins[r]) == LOW) {
        delay(50);
        while (digitalRead(rowPins[r]) == LOW);
        digitalWrite(colPins[c], HIGH);
        pinMode(colPins[c], INPUT);
        return keys[r][c];
      }
    }

    digitalWrite(colPins[c], HIGH);
    pinMode(colPins[c], INPUT);
  }
  return 0;
}

// Raíz cuadrada real (Newton-Raphson)
double sqrt_real(double x) {
  if (x < 0) return -1;  // error para -
  if (x == 0) return 0;
  double guess = x / 2.0;
  for (int i = 0; i < 20; i++) {
    guess = 0.5 * (guess + x / guess);
  }
  return guess;
}

// Mostrar menú según modo
void showMenu() {
  lcd.clear();
  if (!altMode) {
    lcd.setCursor(0, 0);
    lcd.print("Modo 1:");
    lcd.setCursor(0, 1);
    lcd.print("+ - x");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Modo 2:");
    lcd.setCursor(0, 1);
    lcd.print("/ /r raiz");
  }
  delay(1000);
  lcd.clear();
}

// Operaciones normales
void domath() {
  switch (operation) {
    case '+': total = num1 + num2; break;
    case '-': total = num1 - num2; break;
    case '*': total = num1 * num2; break;
    case '/': total = (num2 != 0) ? (int)(num1 / num2) : 0; break;  // División entera
    case 'R': total = (num2 != 0) ? (num1 / num2) : 0; break;       // División real
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(num1);
  lcd.print(" ");
  if (operation == 'R') lcd.print("/r");
  else lcd.print(operation);
  lcd.print(" ");
  lcd.print(num2);

  lcd.setCursor(0, 1);
  lcd.print("= ");
  if (operation == '/') {
    lcd.print(total, 0);  // entero
  } else {
    lcd.print(total, 4);  // decimales
  }

  // Preparar siguiente cálculo
  num1 = total;
  num2 = 0;
  operation = 0;
}

// Pantalla al encender
void setup() {
  // I2C en ESP32-S3 (SDA=8, SCL=9)
  Wire.begin(8, 9);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Calculadora");
  delay(1000);
  showMenu();  // mostrar operaciones iniciales
}

// Ejecución
void loop() {
  button = readKeypad();

  if (button) {
    // Números
    if (button >= '0' && button <= '9') {
      if (operation == 0) {
        num1 = num1 * 10 + (button - '0');
        lcd.setCursor(0, 0);
        lcd.print(num1);
      } else {
        num2 = num2 * 10 + (button - '0');
        lcd.setCursor(0, 1);
        lcd.print(num2);
      }
    }
    // Cambio de modo
    else if (button == 'D') {
      altMode = !altMode;  // alternar modo
      showMenu();
    }
    // Asignación de teclas según modo
    else {
      if (!altMode) {
        if (button == 'A') operation = '+';
        else if (button == 'B') operation = '-';
        else if (button == 'C') operation = '*';
      } else {
        if (button == 'A') operation = '/';   // división entera
        else if (button == 'B') operation = 'R'; // división real
        else if (button == 'C') {
          // RAÍZ INMEDIATA
          double result = sqrt_real(num1);
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("sqrt(");
          lcd.print(num1);
          lcd.print(")");
          lcd.setCursor(0, 1);
          if (result < 0) {
            lcd.print("Error");
          } else {
            lcd.print("= ");
            lcd.print(result, 4);
            num1 = result;  // actualizar num1
          }
          num2 = 0;
          operation = 0;
          return; 
        }
      }

      // Resultado
      if (button == '#') {
        domath();
      }
      // Limpiar
      else if (button == '*') {
        num1 = num2 = total = 0;
        operation = 0;
        lcd.clear();
      }

      // Mostrar operación
      if (operation && (button == 'A' || button == 'B' || button == 'C')) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print(num1);
        lcd.print(" ");
        if (operation == 'R') lcd.print("/r");
        else lcd.print(operation);
      }
    }
  }
}
