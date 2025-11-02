#include "../include/shell.h"
#include <iostream>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <readline/readline.h>
#include <readline/history.h>

// Color codes
const std::string Shell::COLOR_RESET = "\033[0m";
const std::string Shell::COLOR_BLUE = "\033[34m";
const std::string Shell::COLOR_GREEN = "\033[32m";
const std::string Shell::COLOR_YELLOW = "\033[33m";
const std::string Shell::COLOR_RED = "\033[31m";
const std::string Shell::COLOR_CYAN = "\033[36m";
const std::string Shell::COLOR_BOLD = "\033[1m";

Shell::Shell() : running(true) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        currentDirectory = cwd;
    }
}

Shell::~Shell() {
    // Cleanup
}

void Shell::run() {
    std::cout << COLOR_CYAN << COLOR_BOLD;
    std::cout << "╔══════════════════════════════════════════╗\n";
    std::cout << "║      Welcome to CustomShell v1.0         ║\n";
    std::cout << "║      Type 'help' for available commands  ║\n";
    std::cout << "╚══════════════════════════════════════════╝\n";
    std::cout << COLOR_RESET << std::endl;
    
    while (running) {
        std::string command = readCommand();
        
        if (command.empty()) {
            continue;
        }
        
        // Add to history
        history.push_back(command);
        
        // Check for pipeline
        if (command.find('|') != std::string::npos) {
            auto pipeline = parsePipeline(command);
            executePipeline(pipeline);
        } else {
            // Check for background process
            bool background = false;
            if (command.back() == '&') {
                background = true;
                command.pop_back();
                // Trim whitespace
                while (!command.empty() && std::isspace(command.back())) {
                    command.pop_back();
                }
            }
            
            auto args = parseCommand(command);
            if (!args.empty()) {
                if (isBuiltin(args[0])) {
                    executeCommand(args);
                } else {
                    launchProgram(args, background);
                }
            }
        }
    }
}

void Shell::displayPrompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    
    std::string path = cwd;
    std::string home = getenv("HOME") ? getenv("HOME") : "";
    
    // Replace home directory with ~
    if (!home.empty() && path.find(home) == 0) {
        path = "~" + path.substr(home.length());
    }
    
    // Build prompt with readline-compatible escape sequences
    // Use \001 and \002 to mark non-printing characters for readline
    std::string prompt = "\001" + COLOR_GREEN + COLOR_BOLD + "\002";
    prompt += getenv("USER");
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += "@";
    prompt += "\001" + COLOR_BLUE + "\002";
    prompt += "customshell";
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += ":";
    prompt += "\001" + COLOR_YELLOW + "\002";
    prompt += path;
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += "$ ";
    
    // Set readline's prompt
    rl_set_prompt(prompt.c_str());
}

std::string Shell::readCommand() {
    // Build the prompt
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    
    std::string path = cwd;
    std::string home = getenv("HOME") ? getenv("HOME") : "";
    
    // Replace home directory with ~
    if (!home.empty() && path.find(home) == 0) {
        path = "~" + path.substr(home.length());
    }
    
    // Build prompt with proper readline escape sequences
    // \001 and \002 tell readline these are non-printing characters
    std::string prompt = "\001" + COLOR_GREEN + COLOR_BOLD + "\002";
    prompt += getenv("USER");
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += "@";
    prompt += "\001" + COLOR_BLUE + "\002";
    prompt += "customshell";
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += ":";
    prompt += "\001" + COLOR_YELLOW + "\002";
    prompt += path;
    prompt += "\001" + COLOR_RESET + "\002";
    prompt += "$ ";
    
    // Read input with the prompt
    char* input = readline(prompt.c_str());
    if (input == nullptr) {
        running = false;
        std::cout << std::endl;
        return "";
    }
    
    std::string command(input);
    
    // Add to readline history if not empty
    if (!command.empty()) {
        add_history(input);
    }
    
    free(input);
    return command;
}

std::vector<std::string> Shell::parseCommand(const std::string& command) {
    std::vector<std::string> tokens;
    std::istringstream iss(command);
    std::string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

bool Shell::isBuiltin(const std::string& command) {
    return command == "cd" || command == "exit" || command == "history" || 
           command == "clear" || command == "export" || command == "env" ||
           command == "help";
}

int Shell::executeCommand(const std::vector<std::string>& args) {
    if (args.empty()) return 1;
    
    const std::string& cmd = args[0];
    
    if (cmd == "cd") return builtinCd(args);
    if (cmd == "exit") return builtinExit(args);
    if (cmd == "history") return builtinHistory(args);
    if (cmd == "clear") return builtinClear(args);
    if (cmd == "export") return builtinExport(args);
    if (cmd == "env") return builtinEnv(args);
    if (cmd == "help") return builtinHelp(args);
    
    return 1;
}

int Shell::builtinCd(const std::vector<std::string>& args) {
    const char* path;
    
    if (args.size() < 2) {
        path = getenv("HOME");
    } else {
        std::string dir = args[1];
        // Handle tilde expansion
        if (dir == "~" || dir.substr(0, 2) == "~/") {
            const char* home = getenv("HOME");
            if (home) {
                if (dir == "~") {
                    dir = home;
                } else {
                    dir = std::string(home) + dir.substr(1);
                }
            }
        }
        path = dir.c_str();
    }
    
    if (chdir(path) != 0) {
        std::cerr << COLOR_RED << "cd: " << strerror(errno) << COLOR_RESET << std::endl;
        return 1;
    }
    
    return 0;
}

int Shell::builtinExit(const std::vector<std::string>& args) {
    std::cout << COLOR_CYAN << "Goodbye! 👋" << COLOR_RESET << std::endl;
    running = false;
    return 0;
}

int Shell::builtinHistory(const std::vector<std::string>& args) {
    for (size_t i = 0; i < history.size(); ++i) {
        std::cout << COLOR_CYAN << "  " << i + 1 << "  " << COLOR_RESET << history[i] << std::endl;
    }
    return 0;
}

int Shell::builtinClear(const std::vector<std::string>& args) {
    std::cout << "\033[2J\033[1;1H";
    return 0;
}

int Shell::builtinExport(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cerr << COLOR_RED << "export: usage: export VAR=value" << COLOR_RESET << std::endl;
        return 1;
    }
    
    std::string var = args[1];
    size_t pos = var.find('=');
    
    if (pos == std::string::npos) {
        std::cerr << COLOR_RED << "export: usage: export VAR=value" << COLOR_RESET << std::endl;
        return 1;
    }
    
    std::string name = var.substr(0, pos);
    std::string value = var.substr(pos + 1);
    
    setenv(name.c_str(), value.c_str(), 1);
    return 0;
}

int Shell::builtinEnv(const std::vector<std::string>& args) {
    extern char** environ;
    for (char** env = environ; *env != nullptr; ++env) {
        std::cout << COLOR_GREEN << *env << COLOR_RESET << std::endl;
    }
    return 0;
}

int Shell::builtinHelp(const std::vector<std::string>& args) {
    std::cout << COLOR_CYAN << COLOR_BOLD << "\n📚 CustomShell - Built-in Commands:\n" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << "  cd [dir]       " << COLOR_RESET << "- Change directory\n";
    std::cout << COLOR_YELLOW << "  exit           " << COLOR_RESET << "- Exit the shell\n";
    std::cout << COLOR_YELLOW << "  history        " << COLOR_RESET << "- Show command history\n";
    std::cout << COLOR_YELLOW << "  clear          " << COLOR_RESET << "- Clear the screen\n";
    std::cout << COLOR_YELLOW << "  export VAR=val " << COLOR_RESET << "- Set environment variable\n";
    std::cout << COLOR_YELLOW << "  env            " << COLOR_RESET << "- Display environment variables\n";
    std::cout << COLOR_YELLOW << "  help           " << COLOR_RESET << "- Show this help message\n";
    std::cout << "\n" << COLOR_CYAN << "✨ Features:\n" << COLOR_RESET;
    std::cout << "  • Piping support: command1 | command2\n";
    std::cout << "  • Background processes: command &\n";
    std::cout << "  • Command history with arrow keys\n";
    std::cout << "  • Execute any system command\n" << std::endl;
    return 0;
}

int Shell::launchProgram(const std::vector<std::string>& args, bool background) {
    if (args.empty()) return 1;
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // Child process
        std::vector<char*> argv;
        for (const auto& arg : args) {
            argv.push_back(const_cast<char*>(arg.c_str()));
        }
        argv.push_back(nullptr);
        
        if (execvp(argv[0], argv.data()) == -1) {
            std::cerr << COLOR_RED << "customshell: command not found: " << args[0] << COLOR_RESET << std::endl;
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        std::cerr << COLOR_RED << "Error forking" << COLOR_RESET << std::endl;
        return 1;
    } else {
        // Parent process
        if (!background) {
            int status;
            waitpid(pid, &status, 0);
        } else {
            std::cout << COLOR_GREEN << "[Background] PID: " << pid << COLOR_RESET << std::endl;
        }
    }
    
    return 0;
}

std::vector<std::vector<std::string>> Shell::parsePipeline(const std::string& command) {
    std::vector<std::vector<std::string>> pipeline;
    std::istringstream iss(command);
    std::string segment;
    
    while (std::getline(iss, segment, '|')) {
        // Trim whitespace
        size_t start = segment.find_first_not_of(" \t");
        size_t end = segment.find_last_not_of(" \t");
        
        if (start != std::string::npos && end != std::string::npos) {
            segment = segment.substr(start, end - start + 1);
            pipeline.push_back(parseCommand(segment));
        }
    }
    
    return pipeline;
}

int Shell::executePipeline(const std::vector<std::vector<std::string>>& pipeline) {
    if (pipeline.empty()) return 1;
    
    int numCommands = pipeline.size();
    int pipefds[2 * (numCommands - 1)];
    
    // Create all pipes
    for (int i = 0; i < numCommands - 1; ++i) {
        if (pipe(pipefds + i * 2) < 0) {
            std::cerr << COLOR_RED << "Pipe creation failed" << COLOR_RESET << std::endl;
            return 1;
        }
    }
    
    for (int i = 0; i < numCommands; ++i) {
        pid_t pid = fork();
        
        if (pid == 0) {
            // Not the first command: get input from previous pipe
            if (i > 0) {
                if (dup2(pipefds[(i - 1) * 2], STDIN_FILENO) < 0) {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }
            
            // Not the last command: output goes to next pipe
            if (i < numCommands - 1) {
                if (dup2(pipefds[i * 2 + 1], STDOUT_FILENO) < 0) {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }
            
            // Close all pipe file descriptors
            for (int j = 0; j < 2 * (numCommands - 1); ++j) {
                close(pipefds[j]);
            }
            
            // Execute command
            std::vector<char*> argv;
            for (const auto& arg : pipeline[i]) {
                argv.push_back(const_cast<char*>(arg.c_str()));
            }
            argv.push_back(nullptr);
            
            execvp(argv[0], argv.data());
            std::cerr << COLOR_RED << "customshell: command not found: " << pipeline[i][0] << COLOR_RESET << std::endl;
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            std::cerr << COLOR_RED << "Fork failed" << COLOR_RESET << std::endl;
            return 1;
        }
    }
    
    // Close all pipes in parent
    for (int i = 0; i < 2 * (numCommands - 1); ++i) {
        close(pipefds[i]);
    }
    
    // Wait for all children
    for (int i = 0; i < numCommands; ++i) {
        wait(nullptr);
    }
    
    return 0;
}
