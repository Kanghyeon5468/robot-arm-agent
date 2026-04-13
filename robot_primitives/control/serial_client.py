from __future__ import annotations

import json
import time
from typing import Any

import serial


class RobotArmSerialClient:
    def __init__(self, port: str, baudrate: int = 115200, timeout: float = 1.0) -> None:
        self.serial = serial.Serial(port=port, baudrate=baudrate, timeout=timeout)
        time.sleep(2.0)

    def close(self) -> None:
        self.serial.close()

    def _readline(self) -> str:
        raw = self.serial.readline().decode("utf-8", errors="replace").strip()
        return raw

    def send(self, command: str, expect_reply: bool = True) -> str:
        self.serial.reset_input_buffer()
        self.serial.reset_output_buffer()
        self.serial.write(b"RESET\n")
        self.serial.flush()
        time.sleep(0.03)
        self.serial.write((command.strip() + "\n").encode("utf-8"))
        self.serial.flush()

        if not expect_reply:
            return ""

        deadline = time.time() + 2.0
        while time.time() < deadline:
            line = self._readline()
            if line:
                return line
        raise TimeoutError(f"No reply for command: {command}")

    def move(self, joint: str, angle: int) -> str:
        return self.send(f"MOVE {joint} {angle}")

    def step(self, joint: str, delta: int) -> str:
        return self.send(f"STEP {joint} {delta}")

    def spin(self, joint: str, speed: int) -> str:
        return self.send(f"SPIN {joint} {speed}")

    def home(self) -> str:
        return self.send("HOME")

    def stop(self) -> str:
        return self.send("STOP")

    def get_state(self) -> dict[str, Any]:
        reply = self.send("GET_STATE")
        if not reply.startswith("STATE "):
            raise ValueError(f"Unexpected state reply: {reply}")
        return json.loads(reply[6:])
