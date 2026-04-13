# CLI Guide

The Python CLI is the easiest way to control the arm from your computer or from a higher-level agent.

## Setup

```bash
cd robot_primitives
source .venv/bin/activate
```

If you have not installed dependencies yet:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

## Command Pattern

```bash
python -m control.cli --port /dev/cu.usbmodem1101 <command>
```

Replace the port with the board's actual serial device.

## Useful Commands

List all primitives:

```bash
python -m control.cli list
```

Read current state:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 state
```

Move one joint to an angle:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 move shoulder 95
```

Step one joint by a delta:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 step elbow -4
```

Control the continuous rotation servo:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 spin rotate 15
python -m control.cli --port /dev/cu.usbmodem1101 spin rotate 0
```

Run a primitive:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 run ready
python -m control.cli --port /dev/cu.usbmodem1101 run arm_down_small
python -m control.cli --port /dev/cu.usbmodem1101 run open_grip
```

Send safety actions:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 home
python -m control.cli --port /dev/cu.usbmodem1101 stop
```

## How An Agent Uses It

An agent can use the CLI in two ways:

- call the CLI as a shell command
- import the Python modules directly

Shell example:

```bash
python -m control.cli --port /dev/cu.usbmodem1101 run rotate_left_small
```

Python example:

```python
from control.primitives import ArmState, run_primitive
from control.serial_client import RobotArmSerialClient

client = RobotArmSerialClient("/dev/cu.usbmodem1101")
state = ArmState.from_mapping(client.get_state())
state = run_primitive("ready", client, state=state, verbose=True)
client.close()
```
