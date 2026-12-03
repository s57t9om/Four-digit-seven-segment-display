int digits_pin[4] = { 7, 4, 3, 8 };                                                                //A1-A4
int pin[8] = { 6, 2, 10, 12, 13, 5, 9, 11 };                                                       //a-g,dp
const unsigned char leddata[10] = { 0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f };  //0-9
void deal(unsigned char value) {                                                                   //value is leddata,turn the pin to the given number
  for (int n = 0; n < 8; n++) {
    digitalWrite(pin[n], bitRead(value, n));
  }
}
void setup() {
  for (int n = 0; n < 4; n++) {
    pinMode(digits_pin[n], OUTPUT);
  }
  for (int n = 0; n < 8; n++) {
    pinMode(pin[n], OUTPUT);
  }
}

int current_digit = 0;
unsigned long last_time = 0;  //unit is ms
unsigned long current_time;
unsigned long lastTick = 0;
int mm = 0, ss = 0;    // 初始时间，自己设定
bool display = false;  //dispaly the tenth in 0 or nothing

void updateClock() {
  while (millis() - lastTick >= 1000) {
    lastTick += 1000;  // 注意是+=1000，不是=millis()，避免丢失误差
    ss++;
    if (ss == 60) {
      ss = 0;
      mm++;
    }
    if (mm == 60) {
      mm = 0;
      ss = 60;
      display = false;
    }
  }
}


void loop() {
  current_time = millis();

  updateClock();
  if (current_time - last_time >= 1) {
    deal(0);
    last_time = current_time;
    for (int n = 0; n < 4; n++) {
      digitalWrite(digits_pin[n], 1);  //digits全关
      digitalWrite(digits_pin[current_digit], 0);
    }
    if (current_digit == 1) {
      digitalWrite(pin[7], 1);
    }

    if (ss >= 10) {
      display = true;
    }
    if (current_digit == 0 && mm >= 10) {  //A1
      deal(leddata[mm / 10]);
    } else if (current_digit == 1 && mm >= 1) {
      deal(leddata[mm % 10]);                            //取余
    } else if (current_digit == 2 && display == true) {  //
      deal(leddata[ss / 10]);
    } else if (current_digit == 3) {
      deal(leddata[ss % 10]);
    }

    current_digit++;
    if (current_digit == 4) {
      current_digit = 0;
    }
  }
}

