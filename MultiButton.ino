#define PIN_BUZZER 13
#define CHN 0

byte myButtons[] = {4, 5, 18, 19};

unsigned long lastUpdate = 0;
int freq = 800;
bool rising = true;

void setup() {

  for (int i = 0; i < 4; i++) {
    pinMode(myButtons[i], INPUT_PULLUP);
  }

  ledcAttachChannel(PIN_BUZZER, 2000, 10, CHN);
  ledcWriteTone(PIN_BUZZER, 0);
}

void loop() {

  int activeButton = -1;

  for (int i = 0; i < 4; i++) {
    if (digitalRead(myButtons[i]) == LOW) {
      activeButton = i;
      break;
    }
  }

  if (activeButton == -1) {
    ledcWriteTone(PIN_BUZZER, 0);   
    return;
  }

  updateAlarm(activeButton);
}

void updateAlarm(int button) {

  if (millis() - lastUpdate < 10) return;  
  lastUpdate = millis();

  switch (button) {

    case 0:
      if (rising) freq += 20;
      else freq -= 20;

      if (freq > 1600) rising = false;
      if (freq < 800) rising = true;
      break;

    case 1:
      freq = (millis() / 150) % 2 ? 1500 : 2200;
      break;

    case 2:
      freq += 25;
      if (freq > 2500) freq = 400;
      break;

    case 3:
      freq = random(1000, 4000);
      break;
  }

  ledcWriteTone(PIN_BUZZER, freq);
}
