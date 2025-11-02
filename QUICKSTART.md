# CustomShell Quick Reference 🎯

## Building & Running

```bash
# Compile
make

# Run
./customshell

# Clean build files
make clean

# Build and run in one command
make run
```

## Cool Things to Try

### 1. Basic Commands
```bash
ls -la
pwd
echo "Hello World"
whoami
date
```

### 2. Piping (Chain Commands)
```bash
# Count files in directory
ls | wc -l

# Find specific files
ls -la | grep ".cpp"

# Sort and display unique lines
cat file.txt | sort | uniq

# Long pipeline
cat README.md | grep "shell" | wc -l
```

### 3. Background Processes
```bash
# Run in background
sleep 10 &

# Multiple background processes
sleep 5 & sleep 8 & sleep 3 &

# Long-running task
./long_script.sh &
```

### 4. Environment Variables
```bash
# Set variable
export MY_NAME="YourName"

# View all variables
env

# View specific variable
env | grep MY_NAME

# Use in commands (note: our shell doesn't expand $VAR in commands, 
# but the child processes can see exported variables)
```

### 5. Directory Navigation
```bash
# Go home
cd

# Go to parent directory
cd ..

# Go to specific directory
cd /home/user/Documents

# Go to previous directory (in most shells)
cd -
```

### 6. History
```bash
# View command history
history

# Note: Use up/down arrows to navigate history
```

## Built-in Commands Reference

| Command | Example | What it does |
|---------|---------|--------------|
| `cd` | `cd /home` | Change directory |
| `exit` | `exit` | Quit the shell |
| `history` | `history` | Show past commands |
| `clear` | `clear` | Clear screen |
| `export` | `export VAR=value` | Set env variable |
| `env` | `env` | Show all env variables |
| `help` | `help` | Show help message |

## Pro Tips 💡

1. **Test Piping**: `echo "test" | cat` - should output "test"
2. **Background Jobs**: Use `&` at the end of any long-running command
3. **Combine Features**: `ls | grep ".cpp" &` - runs grep in background
4. **Exit Anytime**: Press `Ctrl+D` or type `exit`
5. **Clear Screen**: Type `clear` when terminal gets messy

## Example Session

```bash
$ ./customshell

╔══════════════════════════════════════════╗
║      Welcome to CustomShell v1.0         ║
║      Type 'help' for available commands  ║
╚══════════════════════════════════════════╝

user@customshell:~$ help
[Shows help menu]

user@customshell:~$ ls | grep ".cpp"
main.cpp
shell.cpp

user@customshell:~$ export GREETING="Hello!"

user@customshell:~$ sleep 3 &
[Background] PID: 12345

user@customshell:~$ history
  1  help
  2  ls | grep ".cpp"
  3  export GREETING="Hello!"
  4  sleep 3 &
  5  history

user@customshell:~$ exit
Goodbye! 👋
```

## Debugging Tips

If something doesn't work:

1. **Check if command exists**: Try in regular terminal first
2. **Piping issues**: Make sure each command in pipeline is valid
3. **Background processes**: Check with `ps aux | grep [process]`
4. **Build errors**: Run `make clean && make` to rebuild

## What Makes This Shell Cool? 😎

✅ Written in modern C++17  
✅ Proper process management with fork/exec  
✅ Real piping implementation  
✅ Background process support  
✅ Colored, beautiful output  
✅ Command history  
✅ Environment variable support  
✅ Clean, modular code structure  

---

Have fun exploring! 🚀
