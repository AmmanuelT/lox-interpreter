#ifndef LOX_H_
#define LOX_H_
#include <string>
#include "Interpreter.h"
class Lox{
    static bool hadError;
    static bool hadRuntimeError;
    static const Interpreter interpreter;
    static void report(int line, std::string where, std::string message);



    static void run(std::string source);

    static std::string readFile(std::string path);

    static void runFile(std::string path);

    static void runPrompt();

public:
    
    static void main(int argc, char* argv[]);
    static void error(int line, std::string message);
    void runtimeError(RuntimeException error) const;
};

#endif