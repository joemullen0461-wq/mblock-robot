# Hardware validation and integration record

Date: 2026-12-20. Platform: original Makeblock mBot, mCore, Arduino C++ with MeMCore library. Validation source: operator reported each of the three isolated sketches worked perfectly or worked. Individual measured distances, stopping distances, timing traces and test logs were not supplied.

## Wiring and configuration

| Device | Configuration |
|---|---|
| Ultrasonic sensor | RJ25 PORT_3; PORT_1 attempt did not work |
| Downward line follower | RJ25 PORT_2; reading 3 permits motion |
| Left motor | M1, positive forward |
| Right motor | M2, negative forward |
| RGB LEDs | MeRGBLed(7, 2), setColor index 0 |
| Serial | 9600 baud where initialized |
| Forward speed | PWM command 90 |
| Obstacle threshold | distance strictly below 40 cm |

## Immutable baseline revisions

1. Ultrasonic LED tester: commit 7755064a46009a250166d11015ef78e93b07572c. No motor or floor logic. Red <40 cm, green 40 to <400 cm, blue >=400 cm. Serial distance output, 100 ms delay.
2. Edge/lift detector: commit 05d771ebb9b2626a6a2c95d2129b3faf851af4ee. No ultrasonic logic. Floor state 3: forward/green; otherwise stop/red. 2 ms loop delay. Operator confirmed working; README validation supersedes original pending comment.
3. Hybrid detector: commit fb2153ab703f361a5708d0932fa5e88fa80b84c5. Operator confirmed working. Stop-only obstacle response, no turning or reversing. Exact source preserved.

## Hybrid control flow

1. Check floor; if unsafe, stop and display red.
2. Command motors off before blocking ultrasonic measurement.
3. Measure distance using distanceCm().
4. Recheck floor; if unsafe, stop/red.
5. If distance <40 cm, stop/yellow.
6. Otherwise green and drive forward at PWM 90.
7. Poll floor during 30 iterations with 2 ms delays (nominal 60 ms motion window plus overhead).
8. Stop motors and repeat. Recovery is automatic when both conditions permit motion.

## Regression test matrix

The operator confirmed the modules as working overall; the following are repeatable expected outcomes, not individually recorded measurements.

| Test | Expected hybrid behavior |
|---|---|
| Clear path, safe floor | Forward, green |
| Hand/object within 40 cm | Stop, yellow |
| Remove object | Resume, green if floor safe |
| Left or right floor sensor loses safe reading | Stop, red |
| Lift robot | Stop, red |
| Place robot back down | Resume if path clear |
| Obstacle and unsafe floor together | Stop, red |
| Distance >=400 cm | Treated as clear if floor safe |

## Reproduction

Open the desired .ino in the mBlock Arduino C++ environment with the Makeblock library installed. Connect USB, switch robot on, upload, and test on a safe floor-level surface. For standalone ultrasonic diagnostics, open serial monitor at 9600 baud. Hybrid initializes serial but does not print distance.

## Limitations

- Reflective line sensor cannot guarantee drop-off protection; floor color, reflectivity, geometry and momentum matter. Never test near an actual fall.
- A 400 cm reading may represent missing echo, not verified clearance. This is an intentional current behavior, not fail-safe obstacle detection.
- Motor stop commands do not guarantee instantaneous physical stopping.
- Blocking ultrasonic calls and library overhead affect response timing. Actual latency has not been measured.
- Hybrid drive is pulsed; no autonomous turning, reversing, mapping or route selection yet.
- Exact library version, board package version, battery condition and physical test measurements were not recorded.

## Development rules

Read repository before changes. Preserve verified sketches and commit references. Develop each new behavior in a separate versioned sketch. Record operator validation and any failures without claiming unperformed tests. Next stage: autonomous obstacle avoidance with edge/lift priority, tested separately before promotion.
