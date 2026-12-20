# mBlock Robot

Canonical project reference for the original Makeblock mBot (mCore), Arduino C++.

## Verified baseline — 2026-12-20

- `Ultrasonic_LED_Tester/Ultrasonic_LED_Tester.ino`: user confirmed the latest PORT_3 ultrasonic LED tester works perfectly. Preserve this sketch unchanged as a diagnostic reference.
- Ultrasonic sensor: PORT_3 in the verified sketch (supersedes earlier PORT_1 assumption).
- Serial: 9600 baud; red below 40 cm, green below 400 cm otherwise, blue at 400 cm or above.
- Previously working motor polarity: M1 positive and M2 negative for forward motion.
- Previously working floor sensor configuration: PORT_2, safe surface reading 3. Reconfirm before integrating.

For future firmware, consult this repository first, preserve verified diagnostic sketches, and version new navigation code separately. Integrated obstacle and edge avoidance has not yet been verified with the corrected ultrasonic port. Test on floor level; reflective sensors cannot guarantee fall prevention.

## Verified edge and lift detection — 2026-12-20

User confirmed `Edge_Detection_V1/Edge_Detection_V1.ino` works perfectly on hardware. PORT_2, safe reading 3, forward PWM 90, red stop on edge/lift, green automatic forward recovery on floor. Preserve exact tested sketch; its original pending-validation comment is superseded by this record. No ultrasonic logic. Both standalone modules are now verified by the user; combined navigation remains untested.
