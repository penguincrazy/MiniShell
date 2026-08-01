# MiniShell

A lightweight Unix shell implemented in **C++** that supports command execution, I/O redirection, pipelines, and background process management.

The goal of this project was to gain a deeper understanding of **Unix process management**, **file descriptors**, **inter-process communication (IPC)**, and how real shells execute commands internally.

---

## Features

- Execute external commands using `fork()` and `execvp()`
- Built-in commands
  - `cd`
  - `exit`
- Input redirection (`<`)
- Output redirection (`>`)
- Append output redirection (`>>`)
- Multiple command pipelines (`|`)
- Background process execution (`&`)
- Redirection within pipelines
- Zombie process cleanup using `waitpid(..., WNOHANG)`
- Basic syntax error handling

---

## Project Structure

```
MiniShell/
│
├── include/
│   ├── parser.h
│   ├── executor.h
│   └── shell.h
│
├── src/
│   ├── main.cpp
│   ├── shell.cpp
│   ├── parser.cpp
│   └── executor.cpp
│
├── CMakeLists.txt
└── README.md
```

---
## Demo

![MiniShell Demo](images/ss.png)

## Build

### Requirements

- Linux
- CMake 3.20+
- GCC / Clang
- C++17

### Build Instructions

```bash
git clone <repository-url>

cd MiniShell

mkdir build

cd build

cmake ..

make
```

Run:

```bash
./MiniShell
```

*(If you rename the executable to `minishell`, run `./minishell` instead.)*

---

## Supported Commands

### Execute Commands

```bash
ls

pwd

cat file.txt
```

---

### Input Redirection

```bash
sort < input.txt
```

---

### Output Redirection

```bash
echo Hello > output.txt
```

---

### Append Output

```bash
echo World >> output.txt
```

---

### Pipelines

```bash
cat file.txt | grep hello

cat file.txt | grep hello | wc -l
```

---

### Redirection with Pipelines

```bash
sort < input.txt | uniq

cat input.txt | grep error > errors.txt

cat < input.txt | grep hello | wc -l > result.txt
```

---

### Background Execution

```bash
sleep 5 &
```

The shell immediately returns to the prompt while the process executes in the background.

---

## Architecture

```
                User Input
                     │
                     ▼
               Command Parser
                     │
        ┌────────────┴────────────┐
        │                         │
        ▼                         ▼
 Single Command             Multiple Commands
        │                         │
        ▼                         ▼
 executeSimple()            executePipe()
        │                         │
        └────────────┬────────────┘
                     ▼
               runCommand()
                     │
                     ▼
                execvp()
```

---

## How It Works

The shell follows the same high-level workflow as a Unix shell:

1. Read user input.
2. Tokenize the command.
3. Parse redirections and pipelines.
4. Create child processes using `fork()`.
5. Connect commands using `pipe()` when required.
6. Redirect standard input/output using `dup2()`.
7. Execute programs using `execvp()`.
8. Wait for foreground processes using `waitpid()`.
9. Reap completed background processes using `waitpid(..., WNOHANG)`.

---

## System Calls Used

| System Call | Purpose |
|-------------|---------|
| `fork()` | Create child processes |
| `execvp()` | Execute external programs |
| `waitpid()` | Synchronize with child processes |
| `pipe()` | Inter-process communication |
| `dup2()` | Redirect standard input/output |
| `open()` | Open files for redirection |
| `close()` | Close file descriptors |

---

## Error Handling

MiniShell handles common user errors including:

- Missing input files
- Missing output files
- Invalid pipeline syntax
- Failed process creation
- Failed file opening
- Failed command execution

---

## Learning Outcomes

Building this project provided hands-on experience with:

- Unix process management
- Parent-child process relationships
- File descriptors
- Input/Output redirection
- Pipes and IPC
- Background process execution
- Zombie process cleanup
- Command parsing
- Modular software design
- Modern C++

---

## Future Improvements

Potential enhancements include:

- Command history
- Auto-completion
- Environment variables
- Signal handling (`Ctrl+C`, `Ctrl+Z`)
- Job control (`jobs`, `fg`, `bg`)
- Wildcard expansion
- Quoted strings and escape sequences
- Shell scripting support

---

## Author

**Krishn**

Computer Science Undergraduate

Indian Institute of Technology Gandhinagar

---