# CustomShell Architecture 🏗️

## High-Level Overview

```
┌─────────────────────────────────────────────────┐
│                    User Input                    │
└─────────────────┬───────────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────────┐
│              Shell Main Loop                     │
│  • Display prompt                                │
│  • Read command                                  │
│  • Add to history                                │
└─────────────────┬───────────────────────────────┘
                  │
                  ▼
┌─────────────────────────────────────────────────┐
│            Command Parser                        │
│  • Tokenize input                                │
│  • Check for pipes (|)                          │
│  • Check for background (&)                     │
└─────────┬───────────────────┬───────────────────┘
          │                   │
          ▼                   ▼
┌─────────────────┐  ┌──────────────────────────┐
│  Built-in       │  │  External Program         │
│  Command        │  │  • fork()                 │
│  • cd           │  │  • execvp()               │
│  • exit         │  │  • waitpid()              │
│  • history      │  │                           │
│  • clear        │  │  With Piping:             │
│  • export       │  │  • Create pipes           │
│  • env          │  │  • Set up file descr.    │
│  • help         │  │  • Connect processes      │
└─────────────────┘  └──────────────────────────┘
```

## Component Breakdown

### 1. Shell Class (`shell.h` / `shell.cpp`)

**Core Data:**
- `history`: Vector storing past commands
- `environment`: Map of environment variables
- `currentDirectory`: Current working directory
- `running`: Shell state (true/false)

**Main Methods:**

#### Input Processing
```cpp
run()              // Main event loop
readCommand()      // Get user input
displayPrompt()    // Show colored prompt
```

#### Command Execution
```cpp
parseCommand()         // Tokenize input
executeCommand()       // Execute built-in
launchProgram()        // Execute external program
```

#### Advanced Features
```cpp
parsePipeline()        // Split commands by |
executePipeline()      // Set up pipes and run
```

## How Commands Are Executed

### Simple Command Flow
```
User types: ls -la

1. readCommand() → "ls -la"
2. parseCommand() → ["ls", "-la"]
3. isBuiltin("ls") → false
4. launchProgram(["ls", "-la"])
   ├─ fork() → Create child process
   ├─ Child: execvp("ls", ["ls", "-la"])
   └─ Parent: waitpid() → Wait for child
```

### Pipeline Flow
```
User types: ls | grep ".cpp" | wc -l

1. readCommand() → "ls | grep \".cpp\" | wc -l"
2. parsePipeline() → [["ls"], ["grep", ".cpp"], ["wc", "-l"]]
3. executePipeline()
   ├─ Create pipes: pipe1[read, write], pipe2[read, write]
   ├─ Fork process 1 (ls)
   │  └─ Output → pipe1[write]
   ├─ Fork process 2 (grep)
   │  ├─ Input ← pipe1[read]
   │  └─ Output → pipe2[write]
   ├─ Fork process 3 (wc)
   │  └─ Input ← pipe2[read]
   └─ Wait for all processes
```

## System Calls Used

### Process Management
- **fork()**: Creates a new process (child)
- **execvp()**: Replaces child process with new program
- **waitpid()**: Parent waits for child to finish
- **exit()**: Terminates process

### Inter-Process Communication
- **pipe()**: Creates pipe for data flow between processes
- **dup2()**: Duplicates file descriptor (redirects stdin/stdout)
- **close()**: Closes file descriptors

### File System
- **getcwd()**: Gets current working directory
- **chdir()**: Changes current directory

### Environment
- **getenv()**: Reads environment variable
- **setenv()**: Sets environment variable

## Memory Management

### RAII Principles
- Use `std::vector` for dynamic arrays (automatic cleanup)
- Use `std::string` instead of C strings
- No manual `new`/`delete` needed!

### Process Resources
- File descriptors closed automatically when process exits
- Child processes don't inherit unnecessary file descriptors

## Color Codes

```cpp
"\033[0m"  → Reset
"\033[31m" → Red (errors)
"\033[32m" → Green (username, success)
"\033[33m" → Yellow (path)
"\033[34m" → Blue (shell name)
"\033[36m" → Cyan (info, headers)
"\033[1m"  → Bold
```

## Error Handling

```
User Command
     │
     ▼
┌─────────────────┐
│ Parse & Validate│
└────────┬────────┘
         │
         ▼
    ┌────────┐
    │ Valid? │
    └───┬────┘
        │
    ┌───┴───┐
    │       │
   Yes     No
    │       │
    │       └─→ Print error (red text)
    │           Continue shell loop
    ▼
Execute Command
    │
    ▼
┌───────────────┐
│ Success/Fail? │
└───┬───────────┘
    │
    └─→ Return to shell loop
```

## Threading Model

**Single-threaded** design:
- Main thread runs shell loop
- Forks child processes for external commands
- Parent waits for child (or doesn't for background jobs)

## Future Architecture Improvements

### 1. Signal Handling
```cpp
// Handle Ctrl+C gracefully
signal(SIGINT, handle_sigint);
```

### 2. Job Control
```cpp
struct Job {
    pid_t pid;
    string command;
    bool running;
    bool stopped;
};

vector<Job> jobs;  // Track all background jobs
```

### 3. Command History Persistence
```cpp
// Save to file
~/.customshell_history
```

### 4. Configuration File
```cpp
// Load settings from
~/.customshellrc
```

## Performance Considerations

- **Fast startup**: Minimal initialization
- **Low memory**: No heavy libraries
- **Efficient piping**: Direct process-to-process communication
- **No polling**: Event-driven (waits for input)

## Security Features

✅ **What we do:**
- Use `execvp()` (searches PATH securely)
- Don't execute shell scripts directly
- Child processes inherit minimal environment

⚠️ **What's missing (for educational purposes):**
- Input sanitization could be improved
- No sandboxing of child processes
- No command whitelisting

---

## Code Statistics

```
Lines of Code:
- shell.h:    ~50 lines
- shell.cpp:  ~400 lines
- main.cpp:   ~10 lines
Total:        ~460 lines of C++

Features per LOC: Excellent! 💯
```

## Debugging the Shell

### Using GDB
```bash
g++ -g -std=c++17 src/*.cpp -o customshell
gdb ./customshell

(gdb) break Shell::executePipeline
(gdb) run
(gdb) next
(gdb) print pipeline
```

### Adding Debug Output
```cpp
#define DEBUG 1

#if DEBUG
    std::cout << "DEBUG: " << message << std::endl;
#endif
```

---

This architecture is **clean**, **modular**, and **extensible**. Great for learning systems programming! 🎓
