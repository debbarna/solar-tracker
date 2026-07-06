# Solar Tracking and Power Generation System

A dual-axis solar tracker built on an Arduino Uno that dynamically
orients a solar panel toward the brightest available light source using
an LDR quadrant sensor array and servo-driven pan/tilt.

## Features
- **Quadrant LDR sensing**: 4 light-dependent resistors (top-left,
  top-right, bottom-left, bottom-right) read via the Arduino's ADC
  (`analogRead`) to determine light intensity across the panel's plane.
- **Analog signal acquisition**: raw ADC values are averaged per
  hemisphere (left/right, top/bottom) to compute horizontal and vertical
  light imbalance.
- **PWM servo control**: horizontal (pan) and vertical (tilt) servos are
  driven via the `Servo` library (hardware PWM under the hood) to rotate
  the panel toward maximum light intensity in real time.
- **Dead-band + step smoothing** to prevent servo jitter from minor light
  fluctuations (e.g. passing clouds, shadows).
- **Serial telemetry** for live debugging of sensor readings and current
  servo angles.

## Hardware
| Component | Notes |
|---|---|
| Arduino Uno | Main controller |
| 4x LDR + fixed resistor (voltage divider) | Quadrant layout, separated by a light-blocking divider |
| 2x hobby servo motors | Pan (horizontal) and tilt (vertical) axes |
| Solar panel + mount | Small panel for demonstration/charging |

### Wiring
| Signal | Pin |
|---|---|
| LDR Top-Left | A0 |
| LDR Top-Right | A1 |
| LDR Bottom-Left | A2 |
| LDR Bottom-Right | A3 |
| Pan servo | D9 |
| Tilt servo | D10 |

## How it works
1. Every 100 ms, the four LDR voltage-divider outputs are sampled.
2. Left/right and top/bottom averages are compared to get a horizontal
   and vertical light imbalance.
3. If the imbalance exceeds a dead-band threshold, the corresponding
   servo steps by 1° toward the brighter side, clamped to a safe angular
   range (15°–165°) to protect the mount.
4. This repeats continuously, so the panel tracks the sun's position
   across the sky throughout the day.

## Repo structure
```
src/
  solar_tracker.ino   # Main firmware
```

## Tuning
- `LIGHT_DEAD_BAND`: raise if the tracker jitters under variable cloud
  cover; lower for finer tracking precision.
- `STEP_DEGREES` / `SAMPLE_INTERVAL_MS`: control tracking speed vs.
  smoothness.
- `PAN_MIN/MAX`, `TILT_MIN/MAX`: mechanical safety limits for your mount.

## License
MIT
