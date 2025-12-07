/*
 * Программа для вывода случайных символов на экран ST7735 80x160
 * Program for displaying random characters on ST7735 80x160 screen
 * 
 * Необходимые библиотеки / Required Libraries:
 * - Adafruit GFX Library
 * - Adafruit ST7735 and ST7789 Library
 * 
 * Подключение / Pin Connections:
 * Экран    -> ESP32-C3
 * VCC      -> 3.3V
 * GND      -> GND
 * CS       -> GPIO 7
 * RST      -> GPIO 3
 * DC (A0)  -> GPIO 2
 * MOSI     -> GPIO 6
 * SCK      -> GPIO 4
 */

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// Определение пинов для ESP32-C3 / Pin definitions for ESP32-C3
#define TFT_CS    7   // Chip Select
#define TFT_RST   3   // Reset
#define TFT_DC    2   // Data/Command
#define TFT_MOSI  6   // MOSI
#define TFT_SCLK  4   // SCK

// Инициализация дисплея / Display initialization
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Размеры экрана / Screen dimensions
const int16_t SCREEN_WIDTH = 80;
const int16_t SCREEN_HEIGHT = 160;

// Параметры отображения / Display parameters
uint8_t textSize = 1;        // Размер текста (1-4) / Text size (1-4)
bool clearScreen = true;     // Очищать экран перед новым символом / Clear screen before new character
uint16_t delayTime = 100;    // Задержка между символами (мс) / Delay between characters (ms)

// Доступные символы для вывода / Available characters for display
const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/~`";

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Инициализация дисплея... / Display initialization...");
  
  // Инициализация SPI / SPI initialization
  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  
  // Инициализация дисплея / Display initialization
  // Попробуйте разные типы, если один не работает / Try different types if one doesn't work
  tft.initR(INITR_GREENTAB);  // Для экранов 80x160 часто нужен GREENTAB / For 80x160 screens GREENTAB is often needed
  // tft.initR(INITR_REDTAB);
  // tft.initR(INITR_BLACKTAB);
  
  tft.setRotation(0);
  tft.fillScreen(ST7735_BLACK);
  
  Serial.println("Дисплей готов! / Display ready!");
  Serial.println("Вывод случайных символов... / Displaying random characters...");
  Serial.println();
  Serial.println("Команды через Serial (если нужно) / Serial commands (if needed):");
  Serial.println("  c - очистить экран / clear screen");
  Serial.println("  s - изменить размер текста / change text size");
  Serial.println("  t - переключить режим очистки / toggle clear mode");
  Serial.println("  + - увеличить задержку / increase delay");
  Serial.println("  - - уменьшить задержку / decrease delay");
  Serial.println();
  
  // Начальная очистка / Initial clear
  tft.fillScreen(ST7735_BLACK);
}

void loop() {
  // Проверка команд из Serial / Check for Serial commands
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    handleCommand(cmd);
    // Очищаем буфер / Clear buffer
    while (Serial.available() > 0) {
      Serial.read();
    }
    return;
  }
  
  // Генерируем случайные параметры / Generate random parameters
  int16_t x = random(0, SCREEN_WIDTH - 6 * textSize);  // Учитываем размер символа / Account for character size
  int16_t y = random(0, SCREEN_HEIGHT - 8 * textSize);
  char randomChar = chars[random(0, strlen(chars))];
  uint16_t color = getRandomColor();
  
  // Очищаем экран, если нужно / Clear screen if needed
  if (clearScreen && random(0, 20) == 0) {  // Иногда очищаем для эффекта / Sometimes clear for effect
    tft.fillScreen(ST7735_BLACK);
  }
  
  // Устанавливаем параметры текста / Set text parameters
  tft.setTextSize(textSize);
  tft.setTextColor(color, ST7735_BLACK);
  
  // Выводим символ / Display character
  tft.setCursor(x, y);
  tft.print(randomChar);
  
  // Выводим информацию в Serial / Output information to Serial
  Serial.print("Символ: ' / Character: '");
  Serial.print(randomChar);
  Serial.print("' в позиции ( / ' at position (");
  Serial.print(x);
  Serial.print(", ");
  Serial.print(y);
  Serial.print("), цвет: 0x / color: 0x");
  Serial.print(color, HEX);
  Serial.println();
  
  delay(delayTime);
}

// Получение случайного цвета / Get random color
uint16_t getRandomColor() {
  uint8_t colors[][3] = {
    {255, 0, 0},     // Красный / Red
    {0, 255, 0},     // Зеленый / Green
    {0, 0, 255},     // Синий / Blue
    {255, 255, 0},   // Желтый / Yellow
    {255, 0, 255},   // Пурпурный / Magenta
    {0, 255, 255},   // Голубой / Cyan
    {255, 255, 255}, // Белый / White
    {255, 128, 0},   // Оранжевый / Orange
    {128, 0, 255},   // Фиолетовый / Purple
    {0, 255, 128}    // Бирюзовый / Turquoise
  };
  
  uint8_t idx = random(0, sizeof(colors) / sizeof(colors[0]));
  return tft.color565(colors[idx][0], colors[idx][1], colors[idx][2]);
}

// Обработка команд из Serial / Handle Serial commands
void handleCommand(char cmd) {
  switch (cmd) {
    case 'c':
    case 'C':
      tft.fillScreen(ST7735_BLACK);
      Serial.println("Экран очищен / Screen cleared");
      break;
      
    case 's':
    case 'S':
      textSize++;
      if (textSize > 4) textSize = 1;
      Serial.print("Размер текста: / Text size: ");
      Serial.println(textSize);
      break;
      
    case 't':
    case 'T':
      clearScreen = !clearScreen;
      Serial.print("Режим очистки: / Clear mode: ");
      Serial.println(clearScreen ? "ВКЛ / ON" : "ВЫКЛ / OFF");
      break;
      
    case '+':
      delayTime += 50;
      if (delayTime > 1000) delayTime = 1000;
      Serial.print("Задержка: / Delay: ");
      Serial.print(delayTime);
      Serial.println(" мс / ms");
      break;
      
    case '-':
      delayTime -= 50;
      if (delayTime < 10) delayTime = 10;
      Serial.print("Задержка: / Delay: ");
      Serial.print(delayTime);
      Serial.println(" мс / ms");
      break;
      
    case '\n':
    case '\r':
      break;
      
    default:
      Serial.println("Неизвестная команда. Используйте: c, s, t, +, - / Unknown command. Use: c, s, t, +, -");
      break;
  }
}
