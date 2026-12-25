# Project Report

This is how I built a reaction timer game on Arduino Uno. It has one LED and one button. The LED turns on after a random wait, and the game measures how long I take to press the button.

![Circuit diagram](circuit.png)

## Aim

To build a game that measures reaction time in milliseconds, catches and penalises early presses, rates each attempt and keeps the best time.

## My Starting Point

Before this I had tried LED blink, traffic light and the SOS beacon. From the beacon I already knew how to read a button and use `millis()`. `while` loops and `random()` were new to me. Doing this after the SOS beacon felt very easy, and the beacon acted as my reference.

## Components Used

All of it was simulated in Wokwi.

- Arduino Uno
- Breadboard
- Red LED
- 220 ohm resistor
- Push button
- Jumper wires

## Approach

I first understood what the game has to do, built the circuit and then added one part at a time, testing after each change.

- [x] Wait for a button press
- [x] Measure the reaction time
- [x] Add a random wait
- [x] Catch early presses
- [x] Add the early press penalty
- [x] Fix button bounce
- [x] Add the best time
- [x] Add a speed rating
- [x] Tidy the Serial Monitor output

## Circuit

Pin 8 goes to the 220 ohm resistor, then to the LED anode, and the cathode goes to GND. The resistor limits the current through the LED. The button is between pin 2 and GND. I used `INPUT_PULLUP`, so pin 2 reads `HIGH` when the button is released and `LOW` when pressed.

## 01 Measuring The Press

After turning the LED on, I save the time and wait in a `while` loop until the button is pressed. At first I used an `if`, which checks only once. The `while` loop keeps checking.

<details>
<summary>View code</summary>

```cpp
digitalWrite(8, HIGH);
unsigned long startTime = millis();

while (digitalRead(2) == HIGH) {
}

unsigned long reactionTime = millis() - startTime;
digitalWrite(8, LOW);
```

</details>

## 02 Random Wait

A fixed wait can be guessed, so I used `random()`. The upper number is left out, so `random(1000, 5001)` gives 1000 to 5000 ms.

## 03 Early Press Check

Holding the button before the round gave 0 ms, so the game first waits for release. A tap during `delay()` was also missed, so I replaced it with a `millis()` loop that keeps reading the button. `return` then starts a new round.

<details>
<summary>View code</summary>

```cpp
unsigned long waitTime = random(1000, 5001);
unsigned long waitStart = millis();

while (millis() - waitStart < waitTime) {
  if (digitalRead(2) == LOW) {
    Serial.println("Too early");
    delay(50);
    return;
  }
}
```

</details>

## 04 Button Bounce

The contacts bounce on both press and release. This first showed 0 ms and later printed messages twice. A 50 ms pause after release and another after an early press fixed it.

## 05 Best Time And Rating

`bestTime` is declared above `setup()` and starts at 999999, so the first press becomes the record. The rating uses `if`, `else if` and `else`. Below 300 ms is Fast, 300 to 499 ms is Good and 500 ms or more is Slow.

## 06 Early Press Penalty

Starting a new round was not enough of a penalty, so each early press now adds 200 ms to the next valid time. The rating and best time use this total. The result line also shows how much penalty is included.

<details>
<summary>View code</summary>

```cpp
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
```

</details>

## Summary

I started with measuring a single press and added one thing at a time. The game now waits a random time, penalises early presses, rates each attempt and remembers the best time.

## Challenges Faced

The hardest part for me was understanding `while` and why it had to replace `delay()` during the wait.

I also faced the problems below.

- I had put an `if` where a `while` was needed.
- Releasing the button showed 0 ms because of bounce.
- A quick tap during `delay()` was not detected.
- One early click printed the messages twice.

## Links

- [GitHub repository](https://github.com/Trikano-Root/gdsc-02-reaction-timer-game)
- [Demo video]()
- [Reaction timer on Wokwi](https://wokwi.com/projects/484378447395297281)

### Earlier practice

- [LED blink](https://wokwi.com/projects/484083041586754561)
- [Traffic light](https://wokwi.com/projects/484204634568169473)
- [SOS beacon](https://wokwi.com/projects/484308960445861889)

## References

1. [My SOS beacon project](https://github.com/Trikano-Root/gdsc-01-sos-beacon)

## AI Usage

|AI|Model|Thinking|
|---|---|---|
|Claude|Sonnet 5.6|Medium|

I used AI as my guide for learning during this project. It explained `while`, `random()`, `return` and button bounce, helped me find errors while I wrote the code, and drafted and formatted the report and README.
