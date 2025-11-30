#include <Arduino.h>
#include <FastLED.h>
#include <FreeRTOS.h>
#include <task.h>


#define LED_PIN     25
#define USER_BUTTON 24
#define RGB_PIN     23

CRGB leds[3];  
CRGB::HTMLColorCode colors[] = {
        CRGB::AliceBlue, CRGB::Amethyst, CRGB::AntiqueWhite, CRGB::Aqua, CRGB::Aquamarine, CRGB::Azure, CRGB::Beige, CRGB::Bisque, CRGB::Black,
        CRGB::BlanchedAlmond, CRGB::Blue, CRGB::BlueViolet, CRGB::Brown, CRGB::BurlyWood, CRGB::CadetBlue, CRGB::Chartreuse, CRGB::Chocolate,
        CRGB::Coral, CRGB::CornflowerBlue, CRGB::Cornsilk, CRGB::Crimson, CRGB::Cyan, CRGB::DarkBlue, CRGB::DarkCyan, CRGB::DarkGoldenrod,
        CRGB::DarkGray, CRGB::DarkGrey, CRGB::DarkGreen, CRGB::DarkKhaki, CRGB::DarkMagenta, CRGB::DarkOliveGreen, CRGB::DarkOrange,
        CRGB::DarkOrchid, CRGB::DarkRed, CRGB::DarkSalmon, CRGB::DarkSeaGreen, CRGB::DarkSlateBlue, CRGB::DarkSlateGray, CRGB::DarkSlateGrey,
        CRGB::DarkTurquoise, CRGB::DarkViolet, CRGB::DeepPink, CRGB::DeepSkyBlue, CRGB::DimGray, CRGB::DimGrey, CRGB::DodgerBlue, CRGB::FireBrick,
        CRGB::FloralWhite, CRGB::ForestGreen, CRGB::Fuchsia, CRGB::Gainsboro, CRGB::GhostWhite, CRGB::Gold, CRGB::Goldenrod, CRGB::Gray, CRGB::Grey,
        CRGB::Green, CRGB::GreenYellow, CRGB::Honeydew,CRGB:: HotPink, CRGB::IndianRed, CRGB::Indigo, CRGB::Ivory, CRGB::Khaki, CRGB::Lavender,
        CRGB::LavenderBlush, CRGB::LawnGreen, CRGB::LemonChiffon, CRGB::LightBlue, CRGB::LightCoral, CRGB::LightCyan, CRGB::LightGoldenrodYellow,
        CRGB::LightGreen, CRGB::LightGrey, CRGB::LightPink,CRGB:: LightSalmon, CRGB::LightSeaGreen, CRGB::LightSkyBlue,CRGB:: LightSlateGray,
        CRGB::LightSlateGrey, CRGB::LightSteelBlue, CRGB::LightYellow};

void setup() {
  pinMode(RGB_PIN, OUTPUT);
  FastLED.addLeds<WS2812B, RGB_PIN, GRB>(leds, 1);
  FastLED.setBrightness(1);
  FastLED.show();
}

void loop() {
  static int i = 0;
  FastLED.clear();
  leds[0] = colors[i++];
  FastLED.show();
  if (i >= sizeof(colors) / sizeof(colors[0]))
    i = 0;
  delay(500);
}