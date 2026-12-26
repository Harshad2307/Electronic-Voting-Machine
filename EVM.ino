#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(11, 10, 9, 8, 7, 6);

const byte RED_LED = 13;    // vote recorded / please wait
const byte GREEN_LED = 12;  // ready to vote

// Buttons from left to right: A, B, C, D, RESULT
const byte BUTTONS[5] = {A4, A3, A2, A1, A0};
const char NAMES[4] = {'A', 'B', 'C', 'D'};
int votes[4] = {0, 0, 0, 0};

void setup() {
  for (byte i = 0; i < 5; i++) pinMode(BUTTONS[i], INPUT_PULLUP);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lcd.begin(16, 2);
  showMessage("  ELECTRONIC", " VOTING MACHINE");
  delay(2000);
  showReady();
}

void loop() {
  for (byte i = 0; i < 5; i++) {
    if (digitalRead(BUTTONS[i]) == LOW) {
      delay(30);  // debounce
      if (digitalRead(BUTTONS[i]) != LOW) continue;

      if (i < 4) castVote(i);
      else resultButton();

      waitForRelease();
      showReady();
      break;
    }
  }
}

void showMessage(const char *line1, const char *line2) {
  lcd.clear();
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void showReady() {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  showMessage("Cast your vote", "  A  B  C  D");
}

void castVote(byte c) {
  votes[c]++;
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  showMessage("Vote recorded", "for Candidate ");
  lcd.print(NAMES[c]);
  delay(2000);
}

// Short press: show result. Hold for 3 seconds: reset.
void resultButton() {
  unsigned long start = millis();
  while (digitalRead(BUTTONS[4]) == LOW) {
    if (millis() - start >= 3000) {
      for (byte i = 0; i < 4; i++) votes[i] = 0;
      showMessage("All votes", "reset to 0");
      delay(2000);
      return;
    }
  }
  showResult();
}

void showResult() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcd.clear();
  for (byte i = 0; i < 4; i++) {
    lcd.setCursor((i % 2) * 8, i / 2);
    lcd.print(NAMES[i]);
    lcd.print(": ");
    lcd.print(votes[i]);
  }
  delay(4000);

  int highest = 0;
  byte winner = 0;
  byte count = 0;
  for (byte i = 0; i < 4; i++) {
    if (votes[i] > highest) {
      highest = votes[i];
      winner = i;
      count = 1;
    } else if (votes[i] == highest) {
      count++;
    }
  }

  if (highest == 0) {
    showMessage("No votes yet", "");
  } else if (count > 1) {
    showMessage("Result:", "It's a TIE");
  } else {
    showMessage("Winner:", "Candidate ");
    lcd.print(NAMES[winner]);
  }
  delay(3000);
}

void waitForRelease() {
  for (byte i = 0; i < 5; i++) {
    while (digitalRead(BUTTONS[i]) == LOW) {}
  }
  delay(30);
}