#include <SPI.h>
#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS 10
#define TFT_DC 9

Adafruit_ILI9341 tft(TFT_CS, TFT_DC);
RTC_DS1307 rtc;

const char* days[] = {
  "Sunday", "Monday", "Tuesday",
  "Wednesday", "Thursday", "Friday", "Saturday"
};

const char* months[] = {
  "Jan", "Feb", "Mar", "Apr",
  "May", "Jun", "Jul", "Aug",
  "Sep", "Oct", "Nov", "Dec"
};

void setup() {
  Wire.begin();
  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(ILI9341_BLACK);

  if (!rtc.begin()) {
    tft.setCursor(20, 140);
    tft.setTextColor(ILI9341_RED);
    tft.setTextSize(2);
    tft.println("RTC NOT FOUND");
    while (1);
  }

  if (!rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(35, 25);
  tft.println("DIGITAL CLOCK");

  tft.drawLine(15, 60, 225, 60, ILI9341_WHITE);

  tft.setTextColor(ILI9341_CYAN);
  tft.setCursor(85, 95);
  tft.println("TIME");

  tft.setTextColor(ILI9341_YELLOW);
  tft.setCursor(85, 190);
  tft.println("DATE");

  tft.setTextColor(ILI9341_GREEN);
  tft.setCursor(85, 265);
  tft.println("DAY");
}

void loop() {
  DateTime now = rtc.now();

  char timeText[12];

  sprintf(timeText, "%02d:%02d:%02d",
          now.hour(), now.minute(), now.second());

  tft.fillRect(10, 125, 220, 45, ILI9341_BLACK);
  tft.setTextColor(ILI9341_CYAN);
  tft.setTextSize(3);
  tft.setCursor(20, 135);
  tft.print(timeText);

  char dateText[20];

  sprintf(dateText, "%02d %s %04d",
          now.day(), months[now.month() - 1], now.year());

  tft.fillRect(10, 220, 220, 30, ILI9341_BLACK);
  tft.setTextColor(ILI9341_YELLOW);
  tft.setTextSize(2);
  tft.setCursor(40, 225);
  tft.print(dateText);

  tft.fillRect(10, 290, 220, 30, ILI9341_BLACK);
  tft.setTextColor(ILI9341_GREEN);
  tft.setTextSize(2);
  tft.setCursor(65, 295);
  tft.print(days[now.dayOfTheWeek()]);

  delay(1000);
}