#include <LiquidCrystal_I2C.h>      /*include LCD I2C Library*/
LiquidCrystal_I2C lcd(0x27, 16, 2); /*I2C scanned address defined + I2C screen size*/

#include <string.h>

#define Parfum1 5
#define Parfum2 7
#define prev 2
#define next 9
#define pause 3

char episode1[] = "<Episode 1>";
char episode2[] = "<Episode 2>";
char episode3[] = "<Episode 3>";
int episode = 1;

int currentPause;
int currentPlay;
int currentNext;
int currentPrev;
int hours;
int minutes;
int seconds;
int last_interrupt;

bool pause_state = false;
bool backward_state = false;
bool forward_state = false;
bool pause_flag = false;
bool next_flag = false;
bool prev_flag = false;
bool interrupt_flag = false;

void backward() {
  Serial.println("backward button pressed");
  prev_flag = true;
  if (!backward_state) {
    backward_state = true;
  } else if (backward_state) {
    backward_state = false;
  }
  if (episode == 1) {
    episode = 1;
  } else {
    episode -= 1;
  }
  currentPrev = millis();
  last_interrupt = millis();
  interrupt_flag = true;
}

void forward() {
  Serial.println("forward button pressed");
  next_flag = true;
  if (!forward_state) {
    forward_state = true;
  } else if (forward_state) {
    forward_state = false;
  }
  if (episode == 3) {
    episode = 3;
  } else {
    episode += 1;
  }
  currentNext = millis();
  last_interrupt = millis();
  interrupt_flag = true;
}

void setup() {
  Serial.begin(115200);
  lcd.init();      /*LCD display initialized*/
  lcd.clear();     /*Clear LCD Display*/
  lcd.backlight(); /*Turn ON LCD Backlight*/
  pinMode(Parfum1, OUTPUT);
  pinMode(Parfum2, OUTPUT);
  digitalWrite(Parfum1, LOW);
  digitalWrite(Parfum2, LOW);
  pinMode(prev, INPUT_PULLUP);
  pinMode(pause, INPUT_PULLUP);
  pinMode(next, INPUT_PULLUP);
  // attachInterrupt(digitalPinToInterrupt(2), backward, FALLING);
  // attachInterrupt(digitalPinToInterrupt(3), forward, FALLING);
  Serial.println("Process Begin");
  Serial.println("pin pause: ");
  Serial.println(digitalRead(pause));
}

void loop() {
  if (digitalRead(pause) == HIGH) {
    if (!pause_state) {
      Serial.println("pause started");
      currentPause = millis();
      pause_flag = true;
      digitalWrite(Parfum1, LOW);
      digitalWrite(Parfum2, LOW);
      pause_state = true;
      Serial.println("pause_state =  true");
      delay(1000);
      while (pause_state) {
        lcd.setCursor(0, 0);
        lcd.print("     Paused     ");
        Serial.print("pause_state =");
        Serial.println(pause_state);
        if (digitalRead(pause) == HIGH) {
          Serial.println("pause cancelled");
          currentPlay = millis();
          pause_state = false;
          delay(1000);
        }
      }
    }
  } else {
    if (interrupt_flag == false) {
      if (digitalRead(prev) == HIGH) {
        backward();
      } else if (digitalRead(next) == HIGH) {
        forward();
      }
    }
    Serial.println("masuk ke else");
    if (millis() - last_interrupt > 300) {
      interrupt_flag = false;
    }
    if (episode == 1) {
      lcd.setCursor(2, 0);
      lcd.print(episode1);
    } else if (episode == 2) {
      lcd.setCursor(2, 0);
      lcd.print(episode2);
    } else if (episode == 3) {
      lcd.setCursor(2, 0);
      lcd.print(episode3);
    }
    lcd.setCursor(4, 1);

    hours = millis() / 3600000;
    minutes = (millis() % 3600000) / 60000;
    if (!pause_flag) {
      seconds = (millis() % 60000) / 1000;
      Serial.print("pause_flag: ");
      Serial.println(pause_flag);
      Serial.print("seconds: ");
      Serial.println(seconds);
    } else if (pause_flag) {
      seconds = ((millis() - (currentPlay - currentPause)) % 60000) / 1000;
      Serial.print("pause_flag ");
      Serial.println(pause_flag);
      Serial.print("seconds ");
      Serial.println(seconds);
    }
    if (next_flag) {
      Serial.println("next_flag");
      seconds = ((millis() - currentNext) % 60000) / 1000;
    }
    if (prev_flag) {
      Serial.print("next ");
      Serial.println(currentNext);
      Serial.print("prev ");
      Serial.println(currentPrev);

      if (currentNext > currentPrev) {
        currentPrev = currentNext;
      } else if (currentPrev > currentNext) {
        currentPrev = currentPrev;
      }
      Serial.println("prev_flag");
      seconds = ((millis() - currentPrev) % 60000) / 1000;
    }


    if (hours < 10) {
      lcd.print(0);
      lcd.print(hours);
      lcd.print(":");
    } else {
      lcd.print(hours);
      lcd.print(":");
    }
    if (minutes < 10) {
      lcd.print(0);
      lcd.print(minutes);
      lcd.print(":");
    } else {
      lcd.print(minutes);
      lcd.print(":");
    }
    if (seconds < 10) {
      lcd.print(0);
      lcd.print(seconds);
    } else {
      lcd.print(seconds);
    }
    if (seconds == 5) {
      digitalWrite(Parfum2, HIGH);
      delay(300);
      digitalWrite(Parfum2, LOW);
      Serial.println("detik 5");
    } else if (seconds == 10) {
      digitalWrite(Parfum1, HIGH);
      Serial.println("detik 10");
    } else if (seconds == 15) {
      Serial.println("detik 15");
      digitalWrite(Parfum1, HIGH);
      digitalWrite(Parfum2, HIGH);
    } else {
      digitalWrite(Parfum1, LOW);
      digitalWrite(Parfum2, LOW);
      Serial.println(seconds);
    }
  }
}
