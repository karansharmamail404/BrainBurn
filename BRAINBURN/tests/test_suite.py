#!/usr/bin/env python3
"""
BRAINBURN Reference Virtual Machine & Test Suite
Validates all aspects of the BRAINBURN specification, including custom words.
"""

import sys
import os
import re

KEYWORDS = {
    "STOKE": ">", "PROWL": ">", "RIGHT": ">", ">": ">",
    "QUENCH": "<", "RETREAT": "<", "LEFT": "<", "<": "<",
    "IGNITE": "+", "KINDLE": "+", "INC": "+", "+": "+",
    "SNUFF": "-", "DOUSE": "-", "DEC": "-", "-": "-",
    "SMELT": "*", "FUSE": "*", "MELT": "*", "*": "*",
    "BLISTER": "!", "TWIST": "!", "SWAP": "!", "!": "!",
    "SCORCH": "?", "WARP": "?", "BRANCH": "?", "?": "?",
    "SCREAM": ".", "EMIT": ".", "OUT": ".", ".": ".",
    "DEVOUR": ",", "CONSUME": ",", "INP": ",", "IN": ",", ",": ",",
}

class BrainburnVM:
    def __init__(self, max_steps=10000000):
        self.memory = [0] * 256
        self.dp = 0
        self.acc = 0
        self.flag_z = True
        self.flag_c = False
        self.pc = 0
        self.step_count = 0
        self.max_steps = max_steps
        self.stdout = []
        self.stdin_buffer = []

    def load_code(self, source: str) -> str:
        # Strip comments
        source = re.sub(r"/\*.*?\*/", "", source, flags=re.DOTALL)
        source = re.sub(r"(//|#).*$", "", source, flags=re.MULTILINE)
        
        tokens = []
        pos = 0
        while pos < len(source):
            if source[pos].isspace():
                pos += 1
                continue
            
            # Word keyword
            if source[pos].isalpha():
                m = re.match(r"([a-zA-Z]+)(?:\s*[*x(]?\s*(\d+)\)?)?", source[pos:])
                if m:
                    word = m.group(1).upper()
                    count = int(m.group(2)) if m.group(2) else 1
                    if word in KEYWORDS:
                        tokens.append(KEYWORDS[word] * count)
                    pos += len(m.group(0))
                    continue
            # Single symbol
            elif source[pos] in "><+-*!?.,":
                sym = source[pos]
                m = re.match(r"([><+\-*!?.,])(?:\s*[*x(]?\s*(\d+)\)?)?", source[pos:])
                if m and m.group(2):
                    count = int(m.group(2))
                    tokens.append(sym * count)
                    pos += len(m.group(0))
                else:
                    tokens.append(sym)
                    pos += 1
                continue
            pos += 1
        return "".join(tokens)

    def run(self, source: str, input_str: str = "") -> str:
        code = self.load_code(source)
        self.stdin_buffer = list(input_str.encode('latin1'))
        self.stdout = []
        self.memory = [0] * 256
        self.dp = 0
        self.acc = 0
        self.flag_z = True
        self.flag_c = False
        self.pc = 0
        self.step_count = 0

        while self.pc < len(code):
            if self.step_count >= self.max_steps:
                raise RuntimeError(f"Step limit exceeded ({self.max_steps})")

            inst = code[self.pc]
            self.step_count += 1
            next_pc = self.pc + 1

            if inst == '>':
                self.dp = (self.dp + 1) & 0xFF
            elif inst == '<':
                self.dp = (self.dp - 1) & 0xFF
            elif inst == '+':
                res = self.acc + 1
                self.flag_c = (res > 0xFF)
                self.acc = res & 0xFF
                self.flag_z = (self.acc == 0)
            elif inst == '-':
                self.flag_c = (self.acc == 0)
                self.acc = (self.acc - 1) & 0xFF
                self.flag_z = (self.acc == 0)
            elif inst == '*':
                res = self.acc + self.memory[self.dp]
                self.flag_c = (res > 0xFF)
                self.acc = res & 0xFF
                self.flag_z = (self.acc == 0)
            elif inst == '!':
                self.acc, self.memory[self.dp] = self.memory[self.dp], self.acc
                self.flag_z = (self.acc == 0)
            elif inst == '?':
                if self.acc != 0:
                    raw_val = self.memory[self.dp]
                    offset = raw_val if raw_val < 128 else raw_val - 256
                    target = self.pc + offset
                    next_pc = max(0, target)
            elif inst == '.':
                self.stdout.append(self.acc)
            elif inst == ',':
                if self.stdin_buffer:
                    self.acc = self.stdin_buffer.pop(0) & 0xFF
                else:
                    self.acc = 0
                self.flag_z = (self.acc == 0)

            self.pc = next_pc

        return bytes(self.stdout).decode('latin1', errors='replace')


def run_all_tests():
    vm = BrainburnVM()
    passed = 0
    total = 0

    def assert_eq(test_name, actual, expected):
        nonlocal passed, total
        total += 1
        if actual == expected:
            print(f"  [PASS] {test_name}")
            passed += 1
        else:
            print(f"  [FAIL] {test_name}: expected {repr(expected)}, got {repr(actual)}")

    print("========================================")
    print("BRAINBURN Test Suite Verification")
    print("========================================")

    # 1. Arithmetic & Memory Wrapping
    vm = BrainburnVM()
    vm.run("SNUFF 256")
    assert_eq("Arithmetic 8-bit wrap 0 - 256 -> 0", vm.acc, 0)

    # 2. DP Wrapping
    vm = BrainburnVM()
    vm.run("QUENCH")
    assert_eq("DP underflow wraps to 255", vm.dp, 255)
    vm.run("QUENCH STOKE")
    assert_eq("DP underflow and overflow wraps back to 0", vm.dp, 0)

    # 3. Custom Words: Swap and Fuse
    vm = BrainburnVM()
    vm.run("IGNITE 5 BLISTER IGNITE 3 SMELT")
    assert_eq("Fuse (ACC + memory[DP]) using custom words", vm.acc, 8)
    assert_eq("Memory[0] kept original swapped value", vm.memory[0], 5)

    # 4. Example: hello.bb
    hello_path = os.path.join(os.path.dirname(__file__), "..", "examples", "hello.bb")
    with open(hello_path, "r") as f:
        hello_code = f.read()
    out = vm.run(hello_code)
    assert_eq("hello.bb produces 'Hello, World!\\n'", out, "Hello, World!\n")

    # 5. Example: echo.bb
    echo_path = os.path.join(os.path.dirname(__file__), "..", "examples", "echo.bb")
    with open(echo_path, "r") as f:
        echo_code = f.read()
    out = vm.run(echo_code, "Burn Your Brain!\n")
    assert_eq("echo.bb echoes stream correctly", out, "Burn Your Brain!\n")

    # 6. Example: math.bb
    math_path = os.path.join(os.path.dirname(__file__), "..", "examples", "math.bb")
    with open(math_path, "r") as f:
        math_code = f.read()
    out = vm.run(math_code)
    assert_eq("math.bb computes 3 + 5 = 8", out, "8\n")

    # 7. Example: counter.bb
    counter_path = os.path.join(os.path.dirname(__file__), "..", "examples", "counter.bb")
    with open(counter_path, "r") as f:
        counter_code = f.read()
    out = vm.run(counter_code)
    assert_eq("counter.bb counts '0123456789'", out, "0123456789")

    # 8. Example: fibonacci.bb
    fib_path = os.path.join(os.path.dirname(__file__), "..", "examples", "fibonacci.bb")
    with open(fib_path, "r") as f:
        fib_code = f.read()
    out = vm.run(fib_code)
    assert_eq("fibonacci.bb emits '1 1 2 3 5 8\\n'", out, "1 1 2 3 5 8\n")

    # 9. Example: challenge.bb (Truth machine 0 and 1)
    chal_path = os.path.join(os.path.dirname(__file__), "..", "examples", "challenge.bb")
    with open(chal_path, "r") as f:
        chal_code = f.read()
    out0 = vm.run(chal_code, "0")
    assert_eq("challenge.bb on '0' exits cleanly with '0'", out0, "0")

    vm_loop = BrainburnVM(max_steps=500)
    try:
        vm_loop.run(chal_code, "1")
    except RuntimeError:
        pass
    out1 = bytes(vm_loop.stdout).decode("latin1")
    assert_eq("challenge.bb on '1' enters infinite loop of '1's", out1.startswith("11111111"), True)

    print("\n----------------------------------------")
    print(f"Results: {passed} / {total} tests passed.")
    print("----------------------------------------")
    return 0 if passed == total else 1

if __name__ == "__main__":
    sys.exit(run_all_tests())

