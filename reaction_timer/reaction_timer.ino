unsigned long bestTime = 999999;   // large value so the first press becomes the record
unsigned long penalty = 0;         // extra ms added to the next valid time

void setup() {
  pinMode(2, INPUT_PULLUP);        // button input with pull-up
  pinMode(8, OUTPUT);              // LED output
  Serial.begin(9600);              // start serial communication
}

void loop() {
  digitalWrite(8, LOW);            // LED off at the start

  while (digitalRead(2) == LOW) {  // wait until the button is released
  }
  delay(50);                       // let release bounce settle

  Serial.println("Get ready");

  unsigned long waitTime = random(1000, 5001);   // random wait
  unsigned long waitStart = millis();

  while (millis() - waitStart < waitTime) {      // watch for early presses
    if (digitalRead(2) == LOW) {
      penalty += 200;                            // add 200 ms for each early press
      Serial.println("Too early, 200 ms penalty added");
      Serial.println();
      delay(50);                                 // let press bounce settle
      return;                                    // start a new round
    }
  }

  digitalWrite(8, HIGH);                         // signal to press
  unsigned long startTime = millis();

  while (digitalRead(2) == HIGH) {               // wait for the press
  }

  unsigned long reactionTime = millis() - startTime;
  digitalWrite(8, LOW);

  reactionTime += penalty;                       // include any penalty

  Serial.print("Your time ");
  Serial.print(reactionTime);
  Serial.print(" ms");

  if (penalty > 0) {                             // show the penalty, if any
    Serial.print(" (includes ");
    Serial.print(penalty);
    Serial.print(" ms penalty)");
  }
  penalty = 0;                                   // reset for the next round

  if (reactionTime < 300) {                      // rating
    Serial.println(", Fast");
  }
  else if (reactionTime < 500) {
    Serial.println(", Good");
  }
  else {
    Serial.println(", Slow");
  }

  if (reactionTime < bestTime) {                 // new record
    bestTime = reactionTime;
    Serial.print("New best ");
    Serial.print(bestTime);
    Serial.println(" ms");
  }

  Serial.println();
  delay(2000);                                   // break before next round
}
