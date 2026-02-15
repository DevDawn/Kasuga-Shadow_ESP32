#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "password.h"

// --- 硬件定义 ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define PIN_SDA       12
#define PIN_SCL       13
#define PIN_LED       48

#define M1_IN1 4
#define M1_IN2 5
#define M2_IN1 16
#define M2_IN2 15
#define M3_IN1 8
#define M3_IN2 3
#define M4_IN1 46
#define M4_IN2 9

#define N_1  494  // B4
#define N_2  554  // C#5
#define N_3  622  // D#5
#define N_4  659  // E5
#define N_5  740  // F#5
#define N_6  831  // G#5
#define N_7  932  // A#5
#define N_H1 988  // B5
#define N_H2 1109 // C#6
#define N_H3 1245 // D#6
#define N_H4 1319 // E6
#define N_H5  1480  // 高音 5 (F#6) = N_5(740) * 2
#define N_H6  1661  // 高音 6 (G#6) = N_6(831) * 2
#define N_H7  1865
#define N_L1 247  // 低音 1
#define N_L2 277  // 低音 2
#define N_L3 311  // 低音 3
#define N_L4 330  // 低音 4
#define N_L5 370  // 低音 5 (你要的频率！)
#define N_L6 415  // 低音 6
#define N_L7 466  // 低音 7

#define N_B3 587  // 降3 (b3)
#define N_B7 880  // 降7 (b7)
#define N_S5 784  // 升5 (#5)
#define N_BH3 1175
#define N_BH7 1760
#define N_SH5 1568
#define REST 0

struct Note {
  int freq;
  float beat; // 负数连音
};

Note sheetMusic[] = {
  {N_H3, 2}, {N_H2, 1}, {N_H1, 2}, {N_H2, 1},
  {N_H3, 1.5}, {N_H4, 0.5}, {N_H3, 1}, {N_H2, 2},
  {N_H3, 2}, {N_H2, 1}, {N_H1, 2}, {N_H2, 1},
  {N_H3, 1.5}, {N_H4, 0.5}, {N_H3, 1}, {N_H2, 2},
  {N_H3, 2}, {N_H2, 1}, {N_H1, 2}, {N_H2, 1},
  {N_H3, 1.5}, {N_H4, 0.5}, {N_H3, 1}, {N_H2, 2},
  {N_H3, 2}, {N_H2, 1}, {N_H1, 2}, {N_H2, 1},
  {N_H3, 1.5}, {N_H4, 0.5}, {N_H3, 1}, {N_H2, 2},
  {N_1, 0.5}, {N_2, 0.5}, {N_3, 1}, {N_3, 1},
  {N_2, 1}, {N_4, 1}, {N_3, 1}, {N_2, 1},
  {N_2, 1}, {N_2, 1}, {N_1, 0.5}, {N_1, 0.5},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 2},
  {N_1, 0.5}, {N_2, 0.5}, {N_3, 1.5}, {REST, 3},
  {N_3, 1}, {N_5, 1}, {N_H1, 0.5}, {N_7, 0.5},
  {N_7, 2}, {N_H1, 1}, {N_7, 2}, {N_H1, 1},
  {N_7, 0.5}, {N_6, 0.5}, {N_5, 2}, {N_5, 1},
  {N_2, 1}, {N_4, 1}, {N_4, 2}, {N_3, 1},
  {N_3, 2}, {N_L5, 1}, {N_4, 1}, {N_3, 1},
  {N_2, 1}, {N_3, 2}, {N_5, 1}, {N_1, 3},
  {REST, 2}, {N_1, 1}, {N_2, 1}, {N_1, 1.5},
  {N_1, 0.5}, {N_1, 1}, {N_5, 1}, {N_1, 1},
  {N_4, 2}, {N_3, 1}, {N_2, -0.5}, {N_1, 0.5},
  {N_1, 1}, {N_1, 3}, {REST, 2}, {N_1, 0.5},{N_2, 0.5},//circle start
  {N_3, 1}, {N_3, 1}, {N_2, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 1},
  {N_2, 1}, {N_1, 1}, {N_4, 1}, {N_3, 1},
  {N_2, 1}, {N_2, 2}, {N_1, 0.5}, {N_2, 0.5},
  {N_3, 3}, {REST, 3}, {N_3, 1}, {N_5, 1},
  {N_H1, 1}, {N_7, 2}, {N_H1, 1}, {N_7, 2},
  {N_H1, 1}, {N_7, 0.5}, {N_6, 0.5}, {N_5, 2},
  {N_5, 1}, {N_2, 1}, {N_4, 1}, {N_4, 2},
  {N_3, 1}, {N_3, 2}, {N_L5, 1}, {N_4, 1},
  {N_3, 1}, {N_2, 1}, {N_3, 2}, {N_5, 1},
  {N_1, 3}, {REST, 2}, {N_1, 1}, {N_2, 1},
  {N_1, 1.5}, {N_1, 0.5}, {N_1, 1}, {N_5, 1},
  {N_1, 1}, {N_4, 2}, {N_3, 1}, {N_2, -1},
  {N_1, 1}, {N_1, 1}, {N_1, 3}, {REST, 2},
  {N_1, 0.5}, {N_2, 0.5}, {N_3, 1}, {N_3, 1},
  {N_2, 1}, {N_4, 1}, {N_3, 1}, {N_2, 1},
  {N_2, 1}, {N_2, 1}, {N_1, 1}, {N_4, 1},
  {N_3, 1}, {N_2, 1}, {N_2, 2}, {N_1, 0.5},
  {N_2, 0.5}, {N_3, 3}, {REST, 3}, {N_3, 1},
  {N_5, 1}, {N_H1, 1}, {N_7, 2}, {N_H1, 1},
  {N_7, 2}, {N_H1, 1}, {N_7, 0.5}, {N_6, 0.5},
  {N_5, 2}, {N_5, 1}, {N_2, 1}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_3, 1}, {N_3, 2},
  {N_L5, 1}, {N_4, 1}, {N_3, 1}, {N_2, 1},
  {N_3, 2}, {N_5, 1}, {N_1, 3}, {REST, 2},
  {N_1, 0.5}, {N_1, 0.5}, {N_2, 1}, {N_1, 2},
  {N_1, 1}, {N_5, 1}, {N_1, 1}, {N_4, 1},
  {N_4, 0.5}, {N_4, 0.5}, {N_3, 0.5}, {N_2, 0.5},
  {N_2, -1}, {N_1, 1}, {N_L7, 1}, {N_1, 3},
  {REST, 3}, {N_6, 1}, {N_5, 1}, {N_5, 1},
  {N_5, 1}, {N_4, 1}, {N_4, 1}, {N_3, 1},
  {N_2, 1}, {N_2, 1}, {N_2, 2}, {N_5, 1},
  {N_5, 1}, {N_4, 0.5}, {N_4, 0.5}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 2},
  {N_1, 0.5}, {N_L7, 0.5}, {N_1, 3}, {N_6, 1},
  {N_5, 1}, {N_5, 1}, {N_5, 1}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 1},
  {N_2, 2}, {N_3, 1}, {N_4, 1}, {N_3, 0.5},
  {N_3, 0.5}, {N_3, 0.5}, {N_3, 0.5}, {N_3, 1},
  {N_2, 1}, {N_3, 1}, {N_H2, 2}, {N_H1, 1},
  {N_H1, 2}, {N_H1, 1}, {N_7, 2}, {N_6, 1},
  {N_6, 3}, {REST, 2}, {N_6, 1}, {N_6, 1},
  {N_5, 1}, {N_4, 0.5}, {N_4, 0.5}, {N_4, 3},
  {N_3, 0.5}, {N_4, 0.5}, {N_5, -2}, {N_5, 3},{REST, 3},//circle end
  {N_3, 0.5}, {N_2, 0.5}, {N_3, 0.5}, {N_2, 0.5},//1
  {N_3, 0.5}, {N_4, 0.5}, {N_5, 2}, {N_4, 0.5},
  {N_5, 0.5}, {N_6, 2}, {N_6, 0.5}, {N_7, 0.5},
  {N_H1, 2}, {N_H2, 0.5}, {N_H1, 0.5}, {N_5, 2},
  {N_5, 1}, {N_5, 1}, {N_4, 1}, {N_4, 1},
  {N_3, 2}, {N_3, 0.5}, {N_4, 0.5}, {N_5, 3},{N_3, .5}, {N_2, .5}, {N_3, .5}, {N_2, .5},
  {N_3, .5}, {N_4, .5}, {N_5, 2}, {N_4, .5},
  {N_5, .5}, {N_6, 2},{N_S5, .5}, {N_6, .5}, {N_7, 2}, {REST, .5},
  {N_S5, .5}, {N_H3, 1}, {N_H3, 1}, {REST, .5},
  {N_6, .5}, {N_H4, 1}, {N_H3, 1}, {N_H2, 1},{N_H2, 1.5}, {N_H1, .5}, {N_H1, .5}, {N_7, .5},
  {N_H1, 2}, {N_5, .5}, {N_H1, .5}, {N_H2, -1},
  {N_H1, 1}, {N_H1, 1}, {N_H1, 2}, {N_5, 1},
  {N_H2, 1}, {N_H1, 1}, {N_H1, 1}, {N_H1, 2},
  {N_5, .5}, {N_H1, .5}, {N_H2, 1}, {N_H1, 1},
  {N_H1, 1}, {N_H1, 2}, {N_5, .5}, {N_H1, .5},
  {N_H2, 1.5}, {N_H3, 0.5}, {N_H2, 1}, {N_H1, 2},
  {N_H1, 1}, {N_7, 1}, {N_6, 1}, {N_6, 1},
  {N_6, 2}, {N_5, 1}, {N_5, 2}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_3, 3},
  {REST, 3},{N_3, 1}, {N_4, 1}, {N_3, 1}, {N_4, 1},
  {N_3, 1}, {N_2, .5}, {N_1, .5}, {N_1, -3},
  {N_1, 3}, {N_H3, 1.5}, {N_H4, .5}, {N_H3, 1},
  {N_H2, 2}, {N_1, .5}, {N_2, .5},//1 end
  {N_3, 1}, {N_3, 1}, {N_2, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 1},
  {N_2, 1}, {N_1, 1}, {N_4, 1}, {N_3, 1},
  {N_2, 1}, {N_2, 2}, {N_1, 0.5}, {N_2, 0.5},
  {N_3, 3}, {REST, 3}, {N_3, 1}, {N_5, 1},
  {N_H1, 1}, {N_7, 2}, {N_H1, 1}, {N_7, 2},
  {N_H1, 1}, {N_7, 0.5}, {N_6, 0.5}, {N_5, 2},
  {N_5, 1}, {N_2, 1}, {N_4, 1}, {N_4, 2},
  {N_3, 1}, {N_3, 2}, {N_L5, 1}, {N_4, 1},
  {N_3, 1}, {N_2, 1}, {N_3, 2}, {N_5, 1},
  {N_1, 3}, {REST, 2}, {N_1, 1}, {N_2, 1},
  {N_1, 1.5}, {N_1, 0.5}, {N_1, 1}, {N_5, 1},
  {N_1, 1}, {N_4, 2}, {N_3, 1}, {N_2, -1},
  {N_1, 1}, {N_1, 1}, {N_1, 3}, {REST, 2},
  {N_1, 0.5}, {N_2, 0.5}, {N_3, 1}, {N_3, 1},
  {N_2, 1}, {N_4, 1}, {N_3, 1}, {N_2, 1},
  {N_2, 1}, {N_2, 1}, {N_1, 1}, {N_4, 1},
  {N_3, 1}, {N_2, 1}, {N_2, 2}, {N_1, 0.5},
  {N_2, 0.5}, {N_3, 3}, {REST, 3}, {N_3, 1},
  {N_5, 1}, {N_H1, 1}, {N_7, 2}, {N_H1, 1},
  {N_7, 2}, {N_H1, 1}, {N_7, 0.5}, {N_6, 0.5},
  {N_5, 2}, {N_5, 1}, {N_2, 1}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_3, 1}, {N_3, 2},
  {N_L5, 1}, {N_4, 1}, {N_3, 1}, {N_2, 1},
  {N_3, 2}, {N_5, 1}, {N_1, 3}, {REST, 2},
  {N_1, 0.5}, {N_1, 0.5}, {N_2, 1}, {N_1, 2},
  {N_1, 1}, {N_5, 1}, {N_1, 1}, {N_4, 1},
  {N_4, 0.5}, {N_4, 0.5}, {N_3, 0.5}, {N_2, 0.5},
  {N_2, -1}, {N_1, 1}, {N_L7, 1}, {N_1, 3},
  {REST, 3}, {N_6, 1}, {N_5, 1}, {N_5, 1},
  {N_5, 1}, {N_4, 1}, {N_4, 1}, {N_3, 1},
  {N_2, 1}, {N_2, 1}, {N_2, 2}, {N_5, 1},
  {N_5, 1}, {N_4, 0.5}, {N_4, 0.5}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 2},
  {N_1, 0.5}, {N_L7, 0.5}, {N_1, 3}, {N_6, 1},
  {N_5, 1}, {N_5, 1}, {N_5, 1}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_2, 1},
  {N_2, 2}, {N_3, 1}, {N_4, 1}, {N_3, 0.5},
  {N_3, 0.5}, {N_3, 0.5}, {N_3, 0.5}, {N_3, 1},
  {N_2, 1}, {N_3, 1}, {N_H2, 2}, {N_H1, 1},
  {N_H1, 2}, {N_H1, 1}, {N_7, 2}, {N_6, 1},
  {N_6, 3}, {REST, 2}, {N_6, 1}, {N_6, 1},
  {N_5, 1}, {N_4, 0.5}, {N_4, 0.5}, {N_4, 3},
  {N_3, 0.5}, {N_4, 0.5}, {N_5, -2}, {N_5, 3},{REST, 3},//circle end
  {N_H1, -3}, {N_H1, 2}, {N_BH3, 1}, {N_H1, 3},
  {N_H2, 3}, {N_H3, -3}, {N_H3, 3}, {REST, 1},
  {N_BH3, 1}, {N_H3, 1}, {N_H5, 2}, {N_H2, 1},
  {N_H1, -3}, {N_H1, 2}, {N_BH3, 1},{N_H1, 3}, {N_H2, 3}, {N_H3, 1}, {N_BH3, 2},
  {REST, 1}, {N_BH7, 1}, {N_H6, 1}, {N_BH3, .5},
  {N_H2, .5}, {N_H1, 2}, {N_H1, .5}, {N_H2, .5},
  {N_H1, .5}, {N_H2, .5}, {N_H1, .5}, {N_H2, .5},
  {N_H2, .5}, {N_H1, .5}, {N_H1, .5}, {N_H1, .5},
  {N_H1, .5}, {N_H1, .5}, {N_BH3, 1}, {N_H1, 2},
  {N_H2, .5}, {N_H1, .5}, {N_H1, .5}, {N_H1, .5},
  {N_H1, .5}, {N_H1, .5}, {N_H2, 1}, {N_H1, 1},
  {N_H1, .5}, {N_6, .5}, {N_5, 1}, {N_H3, 1},
  {N_H2, 1}, {N_H2, 3}, {N_H2, .5}, {N_H2, .5},
  {N_H2, 1}, {N_5, .5}, {N_5, .5}, {N_H2, 1},
  {N_H1, 1}, {N_H1, 1}, {N_H1, 3}, {N_H1, 1},
  {N_H1, .5}, {N_6, .5}, {N_H1, 1},{N_H1, .5}, {N_H1, .5}, {N_H2, 1}, {N_H1, 1},
  {N_H2, .5}, {N_H2, .5}, {N_H1, 1}, {REST, 3},
  {N_H2, 1}, {N_H2, .5}, {N_H1, .5}, {N_H2, 1},
  {N_H2, .5}, {N_H2, .5}, {N_H3, 1}, {N_H2, 1},
  {N_H3, 2}, {N_H4, 1}, {N_H3, -3}, {N_H3, -3},
  {N_H3, -3}, {N_H3, -3}, {N_H3, 2}, {N_H2, 1},
  {N_H1, 2}, {N_H2, 1}, {N_H3, 2}, {N_H4, .5},
  {N_H3, .5}, {N_H2, 1}, {N_H3, .5}, {N_H2, .5},
  {N_H1, 1}, {N_H3, 2}, {N_H2, 1}, {N_H1, 2},
  {N_H2, 1},{N_H3, 2}, {N_H4, 1}, {N_SH5, 1}, {N_H3, 1},
  {N_H2, 1}, {N_H2, 3}, {N_SH5, 2}, {N_H7, 1},
  {N_H6, -3}, {N_H6, 3}, {N_3, .5}, {N_2, .5},
  {N_3, .5}, {N_2, .5}, {N_3, .5}, {N_2, .5},
  {N_5, 2}, {N_4, .5}, {N_5, .5},{N_6, 2}, {N_6, .5}, {N_7, .5}, {N_H1, 2},
  {N_H2, .5}, {N_H1, .5}, {N_5, 2}, {N_5, 1},
  {N_5, 1}, {N_4, 1}, {N_4, 1}, {N_3, 2},
  {N_3, .5}, {N_4, .5}, {N_5, 3},
  {N_3, .5}, {N_2, .5}, {N_3, .5}, {N_2, .5},
  {N_3, .5}, {N_4, .5}, {N_5, 2}, {N_4, .5},
  {N_5, .5}, {N_6, 2}, {N_S5, .5}, {N_6, .5},
  {N_7, 2}, {REST, .5}, {N_S5, .5}, {N_H3, 1},
  {N_H3, 1}, {REST, .5}, {N_6, .5}, {N_H4, 1},
  {N_H3, 1}, {N_H2, 1},{N_H2, 1.5}, {N_H1, .5}, {N_H1, .5}, {N_7, .5},
  {N_H1, 2}, {N_5, .5}, {N_H1, .5}, {N_H2, -1},
  {N_H1, 1}, {N_H1, 1}, {N_H1, 2}, {N_5, 1},
  {N_H2, -1}, {N_H1, 1}, {N_H1, 1}, {N_H1, 2},
  {N_H1, 1}, {N_H2, -1}, {N_H1, 1}, {N_H1, 1},
  {N_H1, 2}, {N_H1, .5}, {N_H1, .5},{N_H2, 1.5}, {N_H3, .5}, {N_H2, 1}, {N_H1, 2},
  {N_H1, 1}, {N_7, -1}, {N_6, 1}, {N_6, 1},
  {N_6, 2}, {N_5, 1}, {N_5, 2}, {N_4, 1},
  {N_4, 1}, {N_3, 1}, {N_2, 1}, {N_3, 3},
  {REST, 3}, {N_3, 1}, {N_4, 1}, {N_3, 1},
  {N_4, 1}, {N_3, 1}, {N_2, .5}, {N_1, .5},
  {N_1, 3}, {REST, 3}, {N_4, 1}, {N_4, 2},
  {N_S5, -2}, {N_H1, 1}, {N_H1, -2}, {N_H1, 2},
  {N_H1, 1}, {N_H2, 1}, {N_H1, 1}, {N_H2, 1},
  {N_H1, 1}, {N_H2, .5}, {N_H2, .5}, {N_H1, -2},
  {N_H1, 2}

};

int base_T = 250;

void playChorus(int freq, float beat) {
  bool isSlur = (beat < 0);
  float actual_beat = isSlur ? -beat : beat;
  int total_duration = actual_beat * base_T;

  // 休止符处理
  if (freq == REST) {
    ledcWrite(0, 0); ledcWrite(1, 0); ledcWrite(2, 0); ledcWrite(3, 0);
    delay(total_duration);
    return;
  }

  ledcSetup(0, freq, 8); ledcAttachPin(M1_IN1, 0);
  ledcSetup(1, freq, 8); ledcAttachPin(M2_IN1, 1);
  ledcSetup(2, freq, 8); ledcAttachPin(M3_IN1, 2);
  ledcSetup(3, freq, 8); ledcAttachPin(M4_IN1, 3);

  digitalWrite(M1_IN2, LOW); digitalWrite(M2_IN2, LOW);
  digitalWrite(M3_IN2, LOW); digitalWrite(M4_IN2, LOW);

  ledcWrite(0, 30); ledcWrite(1, 30);
  ledcWrite(2, 30); ledcWrite(3, 30);

  if (isSlur) {
    delay(total_duration);
  } else {
    int gap = total_duration * 0.15;
    int active = total_duration - gap;

    delay(active);

    ledcWrite(0, 0); ledcWrite(1, 0);
    ledcWrite(2, 0); ledcWrite(3, 0);
    delay(gap);
  }
}
Adafruit_SSD1306 *display = nullptr;
void drawCenterText(const String& text, int16_t y, int size) {
  if (!display) return; //以此保护防止空指针
  display->setTextSize(size);
  int charWidth = (size == 1) ? 6 : 12;
  int16_t textWidth = static_cast<int16_t>(text.length() * charWidth);
  int16_t x = static_cast<int16_t>((SCREEN_WIDTH - textWidth) / 2);
  if (x < 0) x = 0;
  display->setCursor(x, y);
  display->print(text);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN1, OUTPUT); pinMode(M2_IN2, OUTPUT);
  pinMode(M3_IN1, OUTPUT); pinMode(M3_IN2, OUTPUT);
  pinMode(M4_IN1, OUTPUT); pinMode(M4_IN2, OUTPUT);

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);

  display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

  if(!display->begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 init failed");
    for(;;);
  }

  display->setTextColor(SSD1306_WHITE);
  display->clearDisplay();

  // 3. 连接 WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWD);
  display->setTextSize(1);
  display->setCursor(0,0);
  display->println("Connecting WiFi...");
  display->display();
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  display->clearDisplay();
  drawCenterText("ESP32-S3 ROS", 10, 1);
  display->drawLine(5, 22, 123, 22, SSD1306_WHITE);
  drawCenterText(WiFi.localIP().toString(), 30, 1);
  drawCenterText("READY", 45, 1);
  display->display();
  Serial.println(WiFi.localIP());
  ArduinoOTA.setHostname("esp32s3-robot");
  ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH) type = "Sketch";
      else type = "FS";
      //for stop logic
      display->clearDisplay();
      drawCenterText("UPDATING...", 10, 1);
      drawCenterText(type, 25, 1);
      display->display();
    })
    .onEnd([]() {
      display->clearDisplay();
      drawCenterText("SUCCESS!", 25, 2);
      display->display();
      delay(500);
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      static int lastP = -1;
      int percent = (progress / (total / 100));
      digitalWrite(PIN_LED, !digitalRead(PIN_LED));
      if (percent != lastP && percent % 10 == 0) {
        lastP = percent;
        display->clearDisplay();
        drawCenterText("OTA...", 5, 1);
        drawCenterText(String(percent) + "%", 25, 2);
        int16_t w = static_cast<int16_t>(map(percent, 0, 100, 0, 120));
        display->drawRect(4, 50, 120, 8, SSD1306_WHITE);
        display->fillRect(4, 50, w, 8, SSD1306_WHITE);
        display->display();
      }
    })
    .onError([](ota_error_t error) {
      display->clearDisplay();
      drawCenterText("ERROR!", 20, 2);
      if (error == OTA_RECEIVE_ERROR) drawCenterText("Recv Fail", 45, 1);
      else if (error == OTA_CONNECT_ERROR) drawCenterText("Conn Fail", 45, 1);
      else drawCenterText("Failed", 45, 1);
      display->display();
      delay(2000);
    });

  ArduinoOTA.begin();
}

void loop() {
  int numNotes = sizeof(sheetMusic) / sizeof(sheetMusic[0]);
  for (int i = 0; i < numNotes; i++) {
    playChorus(sheetMusic[i].freq, sheetMusic[i].beat);
    ArduinoOTA.handle();
  }
  for (int i=0;i<100000;i++) {
    ArduinoOTA.handle();
    delay(10);
  }
}