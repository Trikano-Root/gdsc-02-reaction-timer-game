# Reaction Timer Game

An Arduino Uno game that measures how fast you press a button after an LED turns on, built in Wokwi for GDSC Embedded Inductions (Beginner Task 2). It uses `millis()` to time the random wait and your reaction.

![Circuit diagram](docs/circuit.png)

- [Run it on Wokwi](https://wokwi.com/projects/484378447395297281)
- [GitHub repository](https://github.com/Trikano-Root/gdsc-02-reaction-timer-game)
- [Demo video]()

## How to use

Press the green play button in Wokwi and open the Serial Monitor. Wait for the LED to light, then click the push button as fast as you can. Pressing before the LED turns on prints "Too early", adds a 200 ms penalty to your next time and starts a new round.

| Reaction time | Rating |
|---------------|--------|
| Below 300 ms | Fast |
| 300 to 499 ms | Good |
| 500 ms or more | Slow |

The rating includes any penalty.

## Best time

The fastest time, including any penalty, is kept in `bestTime`. It starts at 999999 so that the first press becomes the record. It is declared outside `loop()` so that it is not reset every round. The record is cleared when the simulation restarts.

## Pin connections

| Arduino pin | Connected to |
|-------------|--------------|
| 8 | 220 Ω resistor, then LED, then GND |
| 2 | Push button, then GND |

The button uses `INPUT_PULLUP`, so it needs no external resistor.

## Files

- `reaction_timer/reaction_timer.ino` is the code
- `reaction_timer/diagram.json` is the Wokwi circuit
- `docs/circuit.png` is the circuit screenshot
- `docs/project_report.md` is the project report
