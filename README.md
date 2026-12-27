# PID Controlled Line Following Robot

Arduino code for a two-motor robot that follows a dark line on a light surface using four IR sensors.

## Hardware

- Arduino-compatible board (such as an Uno)
- 4 digital IR sensors: two on the left, two on the right
- Dual H-bridge motor driver (such as an L298N)
- 2 DC motors with wheels and a chassis
- Battery (the code was tuned with 9 V in mind)

## Wiring

| Component | Signal | Arduino pin |
|---|---|---|
| Left front IR sensor | `IR_L1` | 4 |
| Left back IR sensor | `IR_L2` | 3 |
| Right front IR sensor | `IR_R1` | 11 |
| Right back IR sensor | `IR_R2` | 12 |
| Left motor speed (PWM) | `ENB` | 5 |
| Left motor direction | `IN1`, `IN2` | 9, 10 |
| Right motor speed (PWM) | `ENA` | 6 |
| Right motor direction | `IN3`, `IN4` | 7, 8 |

## How it works

Each sensor reads `0` over the line and `1` over the white surface. The readings are combined into a single error value:

```
error = -3*L1 - 1*L2 + 3*R1 + 1*R2
```

The front sensors carry more weight than the back ones.

| Situation | Error | Robot's response |
|---|---|---|
| All sensors on white | 0 | Goes straight |
| Line under a left sensor | positive | Steers left |
| Line under a right sensor | negative | Steers right |

The controller then adjusts the motor speeds:

```
correction = Kp*error + Ki*integral + Kd*derivative
left speed  = baseSpeed - correction
right speed = baseSpeed + correction
```

Speeds are limited to the PWM range of 0 to 255. Both motors only run forward.

## Settings

| Constant | Value | Purpose |
|---|---|---|
| `Kp` | 25 | Reacts to the current error |
| `Ki` | 0 | Integral term, currently switched off |
| `Kd` | 15 | Damps sudden changes |
| `baseSpeed` | 150 | Speed when there is no error |

Since `Ki` is 0, the robot currently runs as a PD controller.

## How to upload

The code is in `Untitled-1.c`. It uses Arduino functions, so it needs the Arduino toolchain rather than a regular C compiler.

1. Open the Arduino IDE and create a new sketch.
2. Replace its contents with the code from `Untitled-1.c`.
3. Select your board and port, then click **Upload**.

## Limitations

If all four sensors lose the line, the error is 0 and the robot keeps going straight. It has no routine for finding the line again.