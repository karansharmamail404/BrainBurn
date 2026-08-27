# 🔥 BRAINBURN

```
  ____  _____     _    ___ _   _ ____  _   _ ____  _   _ 
 | __ )|  _  \   / \  |_ _| \ | | __ )| | | |  _ \| \ | |
 |  _ \| |_) /  / _ \  | ||  \| |  _ \| | | | |_) |  \| |
 | |_) |  _ <  / ___ \ | || |\  | |_) | |_| |  _ <| |\  |
 |____/|_| \_\/_/   \_\___|_| \_|____/ \___/|_| \_\_| \_|
```

> **«BRAINBURN — Tiny code. Raw machine. Burn your brain.»**

---

## 1. Philosophy

BRAINBURN is an ultra-minimalist, low-level, register-starved esoteric programming language designed around raw virtual machine manipulation. 

**Core Tenets:**
* **Tiny language**: Exactly 9 single-character instructions.
* **Tiny programs**: Complex algorithms compressed into minimal symbol streams.
* **Raw Machine**: No variables, no functions, no types, no classes, no modules, no standard library.
* **Maximum Suffering**: No direct memory increment or convenient loop brackets. All operations pass through a single 8-bit accumulator (`ACC`), destructive memory swaps (`!`), compound fusing (`*`), and signed dynamic relative jumps (`?`).
* **Single-File Pure Execution**: A `.bb` file is a standalone program requiring zero external packages or runtime overhead.

---

## 2. VM Architecture & Memory Model

The BRAINBURN Virtual Machine is a brutally constrained 8-bit Harvard-inspired machine:

```
+-------------------------------------------------------------+
|                     BRAINBURN VM Core                       |
|                                                             |
|  [PC]  Instruction Pointer (0 .. Code Size)                 |
|  [DP]  Data Pointer (8-bit: 0x00 .. 0xFF, wrapping)         |
|  [ACC] Accumulator Register (8-bit: 0x00 .. 0xFF, wrapping) |
|  [Z]   Zero Flag (1 if ACC == 0, else 0)                    |
|  [C]   Carry Flag (1 on overflow / underflow)               |
+-------------------------------------------------------------+
                               |
                               v
+-------------------------------------------------------------+
|             Circular Memory Tape (256 Bytes)                |
|  0x00  0x01  0x02  ...  0xFD  0xFE  0xFF  (wraps modulo 256)|
+-------------------------------------------------------------+
```

* **Memory**: 256 circular bytes (`uint8_t memory[256]`, initialized to `0x00`).
* **Data Pointer (`DP`)**: 8-bit pointer addressing the memory tape. Wraps around boundaries (`0 - 1 = 255`, `255 + 1 = 0`).
* **Accumulator (`ACC`)**: 8-bit primary working register. All mathematical calculations happen exclusively in `ACC`.
* **Program Counter (`PC`)**: Points to the currently active instruction.

---

## 3. Custom Words & Instruction Set

BRAINBURN supports both **readable custom ritual words** (with optional repeat multipliers) and compact single-character opcodes. Case is insensitive, and comments (`#`, `//`, `/* ... */`) are supported.

| Primary Word | Aliases | Opcode | Semantics | Description |
|:---|:---|:---:|---|---|
| **`STOKE`** | `PROWL`, `RIGHT` | `>` | `DP = (DP + 1) & 0xFF` | Step data pointer right (wrapping 0..255). |
| **`QUENCH`** | `RETREAT`, `LEFT` | `<` | `DP = (DP - 1) & 0xFF` | Step data pointer left (wrapping 0..255). |
| **`IGNITE`** | `KINDLE`, `INC` | `+` | `ACC = (ACC + 1) & 0xFF`<br>`Z = (ACC == 0)` | Increment accumulator. Updates `Z` and `C` flags. |
| **`SNUFF`** | `DOUSE`, `DEC` | `-` | `ACC = (ACC - 1) & 0xFF`<br>`Z = (ACC == 0)` | Decrement accumulator. Underflow wraps to 255. |
| **`SMELT`** | `FUSE`, `MELT` | `*` | `ACC = (ACC + mem[DP]) & 0xFF`<br>`Z = (ACC == 0)` | Fuse current memory cell value into ACC. |
| **`BLISTER`** | `TWIST`, `SWAP` | `!` | `swap(ACC, mem[DP])`<br>`Z = (ACC == 0)` | Atomic swap between ACC and `mem[DP]`. Store/load data. |
| **`SCORCH`** | `WARP`, `BRANCH` | `?` | `if (ACC != 0) PC += (int8_t)mem[DP]` | Conditional relative branch by signed 8-bit offset at `mem[DP]`. |
| **`SCREAM`** | `EMIT`, `OUT` | `.` | `putchar(ACC)` | Emits the ASCII character currently in ACC. |
| **`DEVOUR`** | `CONSUME`, `INP` | `,` | `ACC = getchar()`<br>`Z = (ACC == 0)` | Ingests single byte from stdin into ACC (`0` on EOF). |

### Multipliers & Repetition
You can append multiplier counts to any keyword or symbol for readable repetition:
- `IGNITE 8` or `IGNITE*8` or `+8` expands to 8 increment instructions.
- `SNUFF 48` or `-48` expands to 48 decrement instructions.
- `STOKE 2` or `>2` steps two cells to the right.

### Comments & Layout
```brainburn
# Line comments start with '#' or '//'
/* Block comments are also supported */
IGNITE 8 BLISTER    # Load 8 into Cell 0
SMELT 9 SCREAM      # 8 * 9 = 72 ('H'), emit to stdout
```

---

## 4. Why BRAINBURN is Harder than Brainfuck

| Dimension | Brainfuck | BRAINBURN |
|---|---|---|
| **Arithmetic** | Directly on memory tape (`+`, `-` alters `mem[ptr]`) | Restricted to single Accumulator (`ACC`). Memory is read-only unless swapped via `!`. |
| **Control Flow** | Matching static bracket loops (`[` `]`) | Dynamic signed relative jumps (`?`) targeting signed byte offsets stored in memory. |
| **Memory Access** | Direct read/write at pointer | Atomic swap (`!`) or accumulator fusion (`*`). Preserving state requires intentional swap gymnastics. |
| **Loops** | Nested bracket matching handled by parser | Programmers must calculate machine-level relative branch displacements. |
| **Storage Penalty** | Free temporary variables | Accumulator contamination forces strict register lifecycle management. |

---

## 5. Walkthrough: Hello World in BRAINBURN

File: `examples/hello.bb`

```brainburn
# =======================================================
# BRAINBURN: HELLO WORLD RITUAL
# Syntax: Readable Esoteric Thermal Incantation
# Output: "Hello, World!\n"
# =======================================================

# Load base 8 into Accumulator and Blister into Cell 0
IGNITE 8
BLISTER

# Fuse Cell 0 into Accumulator 9 times (8 * 9 = 72 = 'H') and scream
SMELT 9
SCREAM

# Heat up by 29 to reach 101 ('e')
IGNITE 29
SCREAM

# Heat up by 7 to reach 108 ('l') and scream twice
IGNITE 7
SCREAM
SCREAM

# Heat up by 3 to reach 111 ('o')
IGNITE 3
SCREAM

# Cool down by 67 to reach 44 (',')
SNUFF 67
SCREAM

# Cool down by 12 to reach 32 (' ')
SNUFF 12
SCREAM

# Heat up by 55 to reach 87 ('W')
IGNITE 55
SCREAM

# Heat up by 24 to reach 111 ('o')
IGNITE 24
SCREAM

# Heat up by 3 to reach 114 ('r')
IGNITE 3
SCREAM

# Cool down by 6 to reach 108 ('l')
SNUFF 6
SCREAM

# Cool down by 8 to reach 100 ('d')
SNUFF 8
SCREAM

# Cool down by 67 to reach 33 ('!')
SNUFF 67
SCREAM

# Cool down by 23 to reach 10 ('\n')
SNUFF 23
SCREAM
```

### Breakdown:
1. `IGNITE 8 BLISTER` : Loads 8 into ACC, swaps into `mem[0]` (`mem[0] = 8`, `ACC = 0`).
2. `SMELT 9 SCREAM` : Fuses `mem[0]` into ACC 9 times (`8 × 9 = 72` = ASCII `'H'`), emits `'H'`.
3. `IGNITE 29 SCREAM` : Adds 29 (`72 + 29 = 101`), emits `'e'`.
4. `IGNITE 7 SCREAM SCREAM` : Adds 7 (`108`), emits `'l'` twice.
5. `IGNITE 3 SCREAM` : Adds 3 (`111`), emits `'o'`.
6. `SNUFF 67 SCREAM` : Subtracts 67 (`44`), emits `','`.
7. `SNUFF 12 SCREAM` : Subtracts 12 (`32`), emits `' '` (space).
8. `IGNITE 55 SCREAM` : Adds 55 (`87`), emits `'W'`.
9. `IGNITE 24 SCREAM` : Adds 24 (`111`), emits `'o'`.
10. `IGNITE 3 SCREAM` : Adds 3 (`114`), emits `'r'`.
11. `SNUFF 6 SCREAM` : Subtracts 6 (`108`), emits `'l'`.
12. `SNUFF 8 SCREAM` : Subtracts 8 (`100`), emits `'d'`.
13. `SNUFF 67 SCREAM` : Subtracts 67 (`33`), emits `'!'`.
14. `SNUFF 23 SCREAM` : Subtracts 23 (`10`), emits `'\n'`.

---

## 6. Example Programs

All examples reside in the `examples/` directory:

| Program | File | Description | Size |
|---|---|---|---|
| **Hello World** | `examples/hello.bb` | Prints `"Hello, World!\n"` | 240 B |
| **Echo Stream** | `examples/echo.bb` | Echoes input stream until EOF (`>----!,<.,>?`) | 12 B |
| **Decimal Counter** | `examples/counter.bb` | Counts `0` to `9` using 2-cell jump loop | 38 B |
| **Arithmetic (Math)**| `examples/math.bb` | Computes `3 + 5 = 8` and prints result | 89 B |
| **Fibonacci** | `examples/fibonacci.bb` | Generates sequence `1 1 2 3 5 8\n` | 247 B |
| **Truth Machine** | `examples/challenge.bb`| '0' exits cleanly; '1' loops indefinitely | 93 B |

---

## 7. Build Instructions

### Quick Compile (g++ or clang++)
```bash
g++ -std=c++17 -O3 src/brainburn.cpp -o brainburn
```

### Using Make
```bash
make
make test
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

---

## 8. CLI Usage & Debugger

```bash
# Run a BRAINBURN source file
./brainburn examples/hello.bb

# Evaluate inline code directly
./brainburn -e ">----!,<.,>?"

# Run with trace debugger (prints register & memory states)
./brainburn --debug examples/counter.bb

# Interactive single-step debugger
./brainburn --step examples/math.bb

# Set custom instruction step limit
./brainburn --limit 500000 examples/challenge.bb

# Version & Help
./brainburn --version
./brainburn --help
```

### Debugger Output Sample:
```
[000014] PC=0012 DP=0x01 ACC=0x30 ( 48) '0' FLAGS=-- OP='.' MEM[DP]=0x00 (signed: 0) | NEAR MEM:  F9>00 30 00 00 00 00
```

---

## 9. Language Specification Summary

* **Source File Extension**: `.bb`
* **Character Encoding**: Standard ASCII
* **Case Sensitivity**: Single-character symbols only (`><+-*!?.,`)
* **Whitespace**: Ignored entirely
* **Memory Bounds**: 256 bytes circular
* **Arithmetic Bounds**: 8-bit unsigned wrapping (`0x00` – `0xFF`)
* **Jump Behavior**: Signed relative displacement (`int8_t` in range `-128` to `+127`)

---

## 10. Publishing & Contributing

To publish or clone to GitHub:
```bash
git init
git add .
git commit -m "Initial commit: BRAINBURN esoteric programming language v1.0.0"
git branch -M main
git remote add origin https://github.com/<username>/BRAINBURN.git
git push -u origin main
```

Contributions conforming to the philosophy of maximum suffering are welcome via Pull Requests.

---

## 11. License

Released under the **MIT License**. See [LICENSE](LICENSE) for details.
