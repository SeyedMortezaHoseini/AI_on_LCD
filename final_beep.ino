#include <LCDWIKI_GUI.h>
#include <LCDWIKI_SPI.h>

#define MODEL ILI9225
#define CS   A5
#define CD   A3
#define RST  A4
#define SDA  A2
#define SCK  A1
#define LED  -1

LCDWIKI_SPI mylcd(MODEL, CS, CD, -1, SDA, RST, SCK, LED);

#define BLACK   0x0000
#define WHITE   0xFFFF
#define BLUE    0x001F
#define GREEN   0x07E0

#define BUZZER 11

void typeBeep() {
  tone(BUZZER, 1300, 20);   
  delay(15);                
}
void printCharWithBeep(char c, int x, int y) {
  char tmp[2] = { c, '\0' };   
  mylcd.Print_String(tmp, x, y);
  typeBeep();
}

int getTextWidth(String s, uint8_t size) {
  return s.length() * (6 * size);
}

int getTextHeight(uint8_t size) {
  return 8 * size;
}

void drawWrappedText(int x, int y, String text, uint16_t color, uint8_t size)
{
  int maxWidth = 176;
  int cursorX = x;
  int cursorY = y;

  String word = "";
  String line = "";

  mylcd.Set_Text_Size(size);
  mylcd.Set_Text_colour(color);
  mylcd.Set_Text_Back_colour(BLACK);

  for (int i = 0; i < text.length(); i++) {
    char c = text[i];

    if (c == ' ') {
      int lineWidth = getTextWidth(line, size);
      int wordWidth = getTextWidth(word, size);

      if (lineWidth + wordWidth >= maxWidth) {

        // print the whole line character-by-character
        cursorX = x;
        for (int k = 0; k < line.length(); k++) {
          printCharWithBeep(line[k], cursorX, cursorY);
          cursorX += 6 * size;
        }

        cursorY += getTextHeight(size);
        line = word + " ";
      } else {
        line += word + " ";
      }

      word = "";
    } else {
      word += c;
    }
  }

  // Print remaining line
  if (line.length() > 0) {
    cursorX = x;
    for (int k = 0; k < line.length(); k++) {
      printCharWithBeep(line[k], cursorX, cursorY);
      cursorX += 6 * size;
    }
    cursorY += getTextHeight(size);
  }

  // Print remaining word
  if (word.length() > 0) {
    cursorX = x;
    for (int k = 0; k < word.length(); k++) {
      printCharWithBeep(word[k], cursorX, cursorY);
      cursorX += 6 * size;
    }
  }
}
void setup()
{
  Serial.begin(9600);
  pinMode(BUZZER, OUTPUT);

  mylcd.Init_LCD();
  mylcd.Fill_Screen(BLACK);

  drawWrappedText(5, 10, "Waiting for AI response...", GREEN, 2);
}

void loop()
{
  if (Serial.available()) {
    String aiText = Serial.readStringUntil('\n');
    mylcd.Fill_Screen(BLACK);
    drawWrappedText(5, 10, aiText, BLUE, 2);
  }
}
