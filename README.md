# ID26-TeamC-Prototypists

An interactive robotic arm system for remote interaction with cats.

This project explores how a mobile, remotely controlled robot arm can help
people interact with and care for their cats when they are away from home.
The system combines Arduino firmware, Python control tools, computer vision,
and optional Telegram/OpenClaw control.

## Features

- Serial control of the robot arm through Arduino firmware
- Python command-line interface for testing and calibration
- Named motion primitives such as `ready`, `pickup`, and `place`
- JSON-based API for an AI agent or automation workflow
- Telegram control with simple natural-language commands
- OpenClaw/LLM integration for translating natural language into safe actions
- USB webcam and YOLO-based object detection
- Coordinate-based movement using an inverse-kinematics solver

## System Architecture

```text
User / Telegram / OpenClaw
						|
						v
		 Python Control Layer
		 CLI | Agent API | Bot
						|
						v
				USB Serial
						|
						v
		 Arduino Firmware
						|
						v
		 Servos / Stepper / Gripper
```

The Python layer sends validated commands to the Arduino board. The firmware
applies joint limits and controls the servos and stepper motor connected to
the arm.

## Repository Structure

- `robot_primitives/control/` - Python control, CLI, agent API, Telegram bot, and vision tools
- `robot_primitives/firmware/` - Arduino firmware for serial robot-arm control
- `robot_primitives/docs/` - setup, calibration, CLI, and kinematics documentation
- `robot_primitives/code/` - early servo, inverse-kinematics, and hardware experiments
- `UserFeedback/` - user research and testing materials
- `libraries/` - Arduino libraries used by the hardware prototypes

## Quick Start

Create a Python environment and install the control dependencies:

```bash
cd robot_primitives
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

Upload the firmware in `robot_primitives/firmware/` to the Arduino board and
connect the board by USB. Find the available serial port:

```bash
python -m control.cli list-ports
```

Read the arm state or move it to its home position:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 state
python -m control.cli --port /dev/cu.usbmodem1101 home
```

Replace the port with the device reported on your computer.

## Basic CLI Commands

```bash
# Move one joint
python -m control.cli --port /dev/cu.usbmodem1101 move shoulder 95

# Run a named primitive
python -m control.cli --port /dev/cu.usbmodem1101 run ready

# Stop the arm
python -m control.cli --port /dev/cu.usbmodem1101 stop
```

See [robot_primitives/README.md](robot_primitives/README.md) and
[robot_primitives/docs/cli.md](robot_primitives/docs/cli.md) for the complete
command reference.

## Agent API

The JSON API is intended for OpenClaw and other higher-level agents:

```bash
python -m control.agent_api \
	--input '{"action":"state"}'

python -m control.agent_api \
	--input '{"action":"move","joint":"shoulder","angle":95}'

python -m control.agent_api \
	--input '{"action":"move_to","x":530,"y":0,"z":240,"dry_run":true}'
```

The API returns structured JSON with an `ok` field and either a result or an
error message.

## Telegram and OpenClaw

Copy the example environment file and configure the bot token, allowed chat,
and serial port:

```bash
cd robot_primitives
cp .env.example .env
python -m control.telegram_bot
```

Example natural-language commands include:

- `go home`
- `pick up`
- `place it`
- `move shoulder to 95`
- `find blue and nod`

Additional OpenClaw configuration is documented in
[robot_primitives/docs/openclaw.md](robot_primitives/docs/openclaw.md).

## Computer Vision

The webcam stream can expose raw video, annotated YOLO detections, and a
one-shot JSON detection endpoint:

```bash
python -m control.cli stream \
	--camera external \
	--model yolo11n.pt \
	--conf 0.4 \
	--width 640 \
	--height 480 \
	--fps 15
```

See [robot_primitives/README.md](robot_primitives/README.md) for the
detection endpoints and direct detector commands.

## Safety and Current Limitations

This is a hardware prototyping project. Always test with the arm unloaded and
keep a clear area around all moving parts.

- Servo angles and poses require calibration on the physical arm.
- Use the `--dry-run` option before testing coordinate-based movement.
- Joint limits, directions, gripper positions, and continuous-servo stop values may need tuning.
- Collision detection is not implemented yet.
- The current Agent API does not expose elbow movement.
- The inverse-kinematics model is a first-pass model, not a fully calibrated mechanical model.

## Documentation

- [Robot primitive setup](robot_primitives/README.md)
- [Project overview](robot_primitives/docs/overview.md)
- [CLI guide](robot_primitives/docs/cli.md)
- [Calibration guide](robot_primitives/docs/calibration.md)
- [Kinematics](robot_primitives/docs/kinematics.md)

## Research Context

### User Story

We are exploring how a mobile interactive robotic arm can change remote
interaction and emotional connection between people and their cats.

### Demographics

To be completed from user research.

### Behavioral Characteristics

To be completed from user research.

### Goals and Motivations

To be completed from user research.

### Pain Points and Frustrations

To be completed from user research.

## Team and Course Information

### Teaching Assistants

- Primary TA: Wenda Zhao
- Assistant TA: Yuan Liang

### Overleaf

https://www.overleaf.com/7139928963wbhmdxnpvbqp#bda6ed

### Abstract

To be completed.
