//#include <LiquidCrystal_I2C.h>
#define NUM_LEDS 15
#include "FastLED.h"
#include <Wire.h>
#include <stdlib.h>
#include <LiquidCrystal_I2C.h>
#include <LCD_1602_RUS.h>

#define LED_PIN 6
#define BUTTON_PIN 3 // Пін для сенсорної кнопки

CRGB leds[NUM_LEDS];
byte counter;
LCD_1602_RUS lcd(0x27, 16, 2);

const char* positiveMessages[] = {
"YCПIX BЖE HA ШЛЯXY ДO TEБE!",
"ЧYДOBI HOBUHU CKOPO ПPUЙДYTb!",
"PAДICTb Y BAШOMY ЖUTTI!",
"TBOЯ MPIЯ 3ДIЙCHUTbCЯ!",
"ЩACTЯ TEБE HE OБIЙДE!",
"ЧEKAЮTb 3BEPШEHHЯ!",
"3YCUЛЛЯ ПPUHECYTb ПЛOДU!",
"ЧEKAЙ XOPOШUX CЮPПPU3IB!",
"YДAЧA HA BAШOMY БOЦI!",
"ГAPMOHIЯ BЖE ПOPЯД!",
"TAK"
};

const char* negativeMessages[] = {
"НЕБЕЗПЕКА ВЖЕ ПОРЯД",
"OБEPEЖHIШE 3 BUБOPOM",
"ДPY3I MOЖYTb 3PAДUTU",
"OБEPEЖHO 3 OБIЦЯHKAMU",
"BUHUKHYTb HOBI TPYДHOЩI",
"HE ДOBIPЯЙ HE3HAЙOMЦЯM",
"YHUKAЙ PU3UKOBUX CПPAB",
"OЧIKYЙ PO3ЧAPYBAHHЯ",
"HI, ЦE HEMOЖЛUBO",
"TPYДHOЩI 3 ФIHAHCAMU",
"HI"
};

const char* neutralMessages[] = {
"ЧAC ПOKAЖE",
"3AЛUШAЙCЯ CПOKIЙHUM",
"HA ПPABUЛbHOMY ШЛЯXY",
"3A3HAЙ HOBOГO ДOCBIДY",
"БYДb BIДKPUTИЙ",
"HE ПOCПIШAЙ 3 PIШEHHЯMU",
"CUTYAЦIЯ CTAБIЛbHA",
"BCE ЙДE 3A ПЛAHOM",
"MOЖЛUBI HOBI ШЛЯXU",
"BAЖKO ПEPEДБAЧUTU",
"MOЖЛUBO"
};

void printTextWithWrapping(const String& text) {
  lcd.clear(); // Очищаємо дисплей
  int textLength = text.length(); // Довжина тексту
  
  if (textLength <= 16) {
    // Якщо текст вміщується в перший рядок
    lcd.setCursor(0, 0);
    lcd.print(text);
  } else {
    // Знайдемо останній пробіл перед кінцем першого рядка
    int splitIndex = 16; // Індекс, з якого почнемо перевірку
    while (splitIndex > 0 && text[splitIndex] != ' ') {
      splitIndex--;
    }

    // Якщо знайдено пробіл, перенести на наступний рядок після нього
    if (splitIndex == 0) {
      splitIndex = 16; // Якщо пробіл не знайдено, розрізаємо після 16 символів
    }

    String firstLine = text.substring(0, splitIndex); // Перша частина тексту
    String secondLine = text.substring(splitIndex + 1); // Друга частина тексту (або порожній рядок)

    lcd.setCursor(0, 0);
    lcd.print(firstLine); // Виводимо першу частину тексту на перший рядок

    lcd.setCursor(0, 1); // Переходимо на другий рядок
    lcd.print(secondLine); // Виводимо решту тексту на другий рядок
  }
}



void setStripColor(CRGB color) {
  // Функція для зафарбування всієї стрічки в один колір
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = color;
  }
  FastLED.show();
}

void setup() {
  FastLED.addLeds<WS2811, LED_PIN, GRB>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(50);
  
  pinMode(BUTTON_PIN, INPUT); // Налаштовуємо пін кнопки як вхід

  lcd.init(); // Ініціалізація дисплея з параметрами 16x2
  lcd.backlight(); // Увімкнення підсвітки дисплея
}

void loop() {
  if (digitalRead(BUTTON_PIN) == HIGH) { // Якщо кнопка натиснута
    randomSeed(millis()); // Ініціалізуємо генератор випадкових чисел

    lcd.clear(); // Очищаємо екран
    
    String text;
    CRGB color; // Змінна для збереження кольору для стрічки
    int randomChoice = random(3); // Генеруємо випадкове число від 0 до 2 (три варіанти)
    
    if (randomChoice == 0) { // Перший варіант - позитивне повідомлення
      int index = random(11); // Генеруємо випадковий індекс
      text = positiveMessages[index];
      color = CRGB::Green; // Зелений колір для позитивних повідомлень
    } else if (randomChoice == 1) { // Другий варіант - негативне повідомлення
      int index = random(11); // Генеруємо випадковий індекс
      text = negativeMessages[index];
      color = CRGB::Red; // Червоний колір для негативних повідомлень
    } else { // Третій варіант - нейтральне повідомлення
      int index = random(11); // Генеруємо випадковий індекс
      text = neutralMessages[index];
      color = CRGB::Blue; // Блакитний колір для нейтральних повідомлень
    }

    // Виводимо текст з перенесенням на другу стрічку, якщо він не вміщається
    printTextWithWrapping(text);
    
    // Змінюємо колір світлодіодної стрічки
    setStripColor(color);

    delay(5000); // Очікуємо 5 секунд
    lcd.clear(); // Очищаємо дисплей після 5 секунд
    
    while (digitalRead(BUTTON_PIN) == HIGH); // Чекаємо, поки кнопка буде відпущена
  } else {
    // Якщо кнопка не натиснута, анімація світлодіодів працює
    for (int i = 0; i < NUM_LEDS; i++ ) {         // від 0 до першої третини
      leds[i] = CHSV(counter + i * 2, 255, 255);  // HSV. Зміна HUE (колір)
    }
    counter++;        // counter змінюється від 0 до 255 (тип даних byte)
    FastLED.show();
    delay(5);         // швидкість руху райдуги
  }
}
