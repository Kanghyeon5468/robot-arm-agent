# Robot Primitive Calibration Starter

This folder is the first step toward a calibration-friendly control stack for the robot arm.

It gives you:

- Arduino firmware for safe serial control with joint limits
- Python tools for sending commands and running named primitives
- A simple workflow for discovering safe angles and useful poses on the real arm

## Project Layout

- `firmware/openclaw_primitive_bridge/openclaw_primitive_bridge.ino`
- `control/config.py`
- `control/serial_client.py`
- `control/primitives.py`
- `control/cli.py`
- `docs/overview.md`
- `docs/cli.md`
- `docs/calibration.md`

## Start Here

1. Read [docs/overview.md](./docs/overview.md)
2. Set up Python dependencies
3. Upload the Arduino sketch
4. Follow [docs/calibration.md](./docs/calibration.md)

## Quick Setup

```bash
cd robot_primitives
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

## Important Note

The angles and poses in this project are safe guesses, not hardware-verified values.

Expect to tune:

- joint directions
- joint min and max values
- gripper open and closed values
- shoulder/elbow/wrist coordination
- rotate stop value for the continuous servo
