#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <map>
#include <memory>

class Shell {
public:
    Shell();
    ~Shell();
    
    void run();
    
private:
    std::vector<std::string> history;
    std::map<std::string, std::string> environment;
    std::string currentDirectory;
    bool running;
    
    // Core functions
    std::string readCommand();
    std::vector<std::string> parseCommand(const std::string& command);
    int executeCommand(const std::vector<std::string>& args);
    
    // Built-in commands
    int builtinCd(const std::vector<std::string>& args);
    int builtinExit(const std::vector<std::string>& args);
    int builtinHistory(const std::vector<std::string>& args);
    int builtinClear(const std::vector<std::string>& args);
    int builtinExport(const std::vector<std::string>& args);
    int builtinEnv(const std::vector<std::string>& args);
    int builtinHelp(const std::vector<std::string>& args);
    
    // Helper functions
    void displayPrompt();
    bool isBuiltin(const std::string& command);
    int launchProgram(const std::vector<std::string>& args, bool background = false);
    std::vector<std::vector<std::string>> parsePipeline(const std::string& command);
    int executePipeline(const std::vector<std::vector<std::string>>& pipeline);
    
    // Colors
    static const std::string COLOR_RESET;
    static const std::string COLOR_BLUE;
    static const std::string COLOR_GREEN;
    static const std::string COLOR_YELLOW;
    static const std::string COLOR_RED;
    static const std::string COLOR_CYAN;
    static const std::string COLOR_BOLD;
};

#endif // SHELL_H
