# Connecting a SPI Screen to the ESP32 / Подключение SPI экрана к ESP32

[English](#english) | [Русский](#русский)

---

## English

### Description

This project demonstrates how to connect and use a ST7735 80x160 SPI display with ESP32-C3 microcontroller. The program displays random characters on the screen with various colors and positions.

### Features

- Display random characters on ST7735 80x160 screen
- Multiple colors for characters
- Adjustable text size and delay
- Serial commands for control
- Support for ESP32-C3

### Hardware Requirements

- ESP32-C3 development board
- ST7735 80x160 SPI display
- Jumper wires

### Pin Connections

| Display Pin | ESP32-C3 Pin |
|-------------|--------------|
| VCC         | 3.3V         |
| GND         | GND          |
| CS          | GPIO 7       |
| RST         | GPIO 3       |
| DC (A0)     | GPIO 2       |
| MOSI        | GPIO 6       |
| SCK         | GPIO 4       |

### Required Libraries

Install the following libraries via Arduino Library Manager:

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library

Or add to `libraries.txt`:
```
Adafruit_GFX
Adafruit_ST7735
```

### Installation

1. Clone this repository:
   ```bash
   git clone <repository-url>
   cd Connecting-a-SPI-screen-to-the-ESP32
   ```

2. Open `random_chars/random_chars.ino` in Arduino IDE

3. Install required libraries (see above)

4. Select your board: Tools → Board → ESP32 Arduino → ESP32C3 Dev Module

5. Upload the code to your ESP32-C3

### Usage

After uploading, the program will start displaying random characters on the screen. You can control it via Serial Monitor (115200 baud):

- `c` or `C` - Clear screen
- `s` or `S` - Change text size (cycles 1-4)
- `t` or `T` - Toggle screen clear mode
- `+` - Increase delay
- `-` - Decrease delay

### Configuration

You can modify the following parameters in the code:

- `textSize` - Text size (1-4)
- `clearScreen` - Whether to clear screen before new character
- `delayTime` - Delay between characters (ms)
- `chars[]` - Available characters to display

### Version

Current version: See [VERSION](VERSION) file

### License

See [LICENSE](LICENSE) file for details.

### Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

---

## Русский

### Описание

Этот проект демонстрирует, как подключить и использовать SPI дисплей ST7735 80x160 с микроконтроллером ESP32-C3. Программа выводит случайные символы на экран с различными цветами и позициями.

### Возможности

- Вывод случайных символов на экран ST7735 80x160
- Множество цветов для символов
- Настраиваемый размер текста и задержка
- Команды через Serial для управления
- Поддержка ESP32-C3

### Требования к оборудованию

- Плата разработки ESP32-C3
- SPI дисплей ST7735 80x160
- Соединительные провода

### Подключение пинов

| Пин дисплея | Пин ESP32-C3 |
|-------------|--------------|
| VCC         | 3.3V         |
| GND         | GND          |
| CS          | GPIO 7       |
| RST         | GPIO 3       |
| DC (A0)     | GPIO 2       |
| MOSI        | GPIO 6       |
| SCK         | GPIO 4       |

### Необходимые библиотеки

Установите следующие библиотеки через Менеджер библиотек Arduino:

- Adafruit GFX Library
- Adafruit ST7735 and ST7789 Library

Или добавьте в `libraries.txt`:
```
Adafruit_GFX
Adafruit_ST7735
```

### Установка

1. Клонируйте этот репозиторий:
   ```bash
   git clone <repository-url>
   cd Connecting-a-SPI-screen-to-the-ESP32
   ```

2. Откройте `random_chars/random_chars.ino` в Arduino IDE

3. Установите необходимые библиотеки (см. выше)

4. Выберите вашу плату: Инструменты → Плата → ESP32 Arduino → ESP32C3 Dev Module

5. Загрузите код на ваш ESP32-C3

### Использование

После загрузки программа начнет выводить случайные символы на экран. Вы можете управлять ею через Serial Monitor (115200 бод):

- `c` или `C` - Очистить экран
- `s` или `S` - Изменить размер текста (цикл 1-4)
- `t` или `T` - Переключить режим очистки экрана
- `+` - Увеличить задержку
- `-` - Уменьшить задержку

### Настройка

Вы можете изменить следующие параметры в коде:

- `textSize` - Размер текста (1-4)
- `clearScreen` - Очищать ли экран перед новым символом
- `delayTime` - Задержка между символами (мс)
- `chars[]` - Доступные символы для вывода

### Версия

Текущая версия: См. файл [VERSION](VERSION)

### Лицензия

Подробности см. в файле [LICENSE](LICENSE).

### Вклад в проект

Вклад приветствуется! Пожалуйста, не стесняйтесь отправлять Pull Request.
