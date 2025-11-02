# CustomShell

A feature-rich, modern Unix shell implementation in C++ with colored output, command history, piping support, and more!

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

## Features

- **Colored Terminal Output** - Beautiful, readable prompts and messages
- **Command History** - Navigate through previous commands with arrow keys
- **Pipeline Support** - Chain commands together with pipes (`|`)
- **Background Processes** - Run commands in the background with `&`
- **Built-in Commands** - Essential shell commands implemented natively
- **Environment Variables** - Full support for setting and reading env vars
- 💻 **Tab Completion** - Command completion using readline library

## Quick Start

### Prerequisites

- C++ compiler with C++17 support (g++ or clang++)
- GNU Readline library
- Linux/Unix-based system

### Installation

```bash
# Clone the repository
git clone https://github.com/yourusername/custom-shell.git
cd custom-shell

# Build the project
make

# Run the shell
./customshell

# Optional: Install system-wide
sudo make install
```

### Installing Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get install build-essential libreadline-dev
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc-c++ readline-devel
```

**macOS:**
```bash
brew install readline
```

## Usage

### Built-in Commands

| Command | Description |
|---------|-------------|
| `cd [directory]` | Change the current directory |
| `exit` | Exit the shell |
| `history` | Display command history |
| `clear` | Clear the terminal screen |
| `export VAR=value` | Set an environment variable |
| `env` | Display all environment variables |
| `help` | Show help message with available commands |

### Advanced Features

**Pipelines:**
```bash
ls -la | grep "txt" | wc -l
cat file.txt | sort | uniq
```

**Background Processes:**
```bash
sleep 10 &
./long-running-script.sh &
```

**Environment Variables:**
```bash
export MY_VAR=hello
echo $MY_VAR
```

## Project Structure

```
custom-shell/
├── include/
│   └── shell.h          # Shell class declaration
├── src/
│   ├── main.cpp         # Entry point
│   └── shell.cpp        # Shell implementation
├── Makefile             # Build configuration
└── README.md            # This file
```

## Building from Source

```bash
# Build the project
make

# Clean build artifacts
make clean

# Build and run
make run
```

## How It Works

CustomShell is built using modern C++ practices and Unix system calls:

- **Process Management**: Uses `fork()` and `execvp()` for command execution
- **Piping**: Implements inter-process communication using `pipe()` and `dup2()`
- **Command Parsing**: Tokenizes input and handles special characters
- **Signal Handling**: Gracefully handles interrupts and background processes
- **Readline Integration**: Provides command history and line editing

## Technical Details

- **Language**: C++17
- **Libraries**: 
  - GNU Readline (for command history and completion)
  - POSIX system calls (fork, exec, pipe, etc.)
- **Build System**: GNU Make
- **Portability**: Linux/Unix systems

## Contributing

Contributions are welcome! Here are some ways you can contribute:

- Report bugs and issues
- Suggest new features
- Improve documentation
- Submit pull requests

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Learning Objectives

This project demonstrates:

- Unix process management and system calls
- Inter-process communication (IPC)
- C++ object-oriented design
- Memory management and RAII principles
- String parsing and tokenization
- File descriptor manipulation
- Signal handling

## Future Enhancements

- [ ] Command auto-completion
- [ ] Input/Output redirection (`>`, `<`, `>>`)
- [ ] Job control (fg, bg, jobs)
- [ ] Glob expansion (`*.txt`)
- [ ] Script execution support
- [ ] Configuration file support
- [ ] Custom aliases
- [ ] Plugin system

## 📧 Contact

Project Link: [https://github.com/MikeyTaf/custom-shell](https://github.com/MikeyTaf/custom-shell)

---


