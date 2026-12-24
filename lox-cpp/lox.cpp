#include<iostream>
#include <fstream>
#include <memory>
#include "lox.h"
#include "Interpreter.h"
#include "Scanner.h"
#include "Parser.h"
#include "Token.h"
#include "AstPrinter.h"
#include "Resolver.h"

bool Lox::hadError = false;
bool Lox::hadRuntimeError = false;
Interpreter Lox::interpreter = Interpreter();

void Lox::report(int line, std::string where, std::string message){
    std::cerr << "[line " << line << "] + Error " << where << ": " << message << std::endl;
    Lox::hadError = true;
}

void Lox::error(int line, std::string message){
    report(line, "", message);
}

void Lox::runtimeError(RuntimeException error) const{
    std::cout << error.getMessage();
    std::cout << "\n[line " + std::to_string(error.getToken().line) + "]"  << std::endl;
    Lox::hadRuntimeError = true;
}

void Lox::run(std::string source){
    Scanner scanner(source);
    std::vector<Token> tokens = scanner.scanTokens();

    Parser parser(tokens);

    std::vector<std::shared_ptr<Stmt>> statements = parser.parse();

    if (hadError) return;

    //AstPrinter printer;
    
    Resolver resolver = Resolver(Lox::interpreter);
    resolver.resolve(statements);

    // Stop if there was a resolution error.
    if (hadError) return;

    Lox::interpreter.interpret(statements);
    //std::cout << printer.print(expressions) << std::endl;
}

std::string Lox::readFile(std::string path) {
    std::ifstream fileStream(path);

    if (!fileStream.is_open()){
        std::cerr << "Error opening the file!";
        return "";
    }

    std::string fileContents;
    std::string line;
    while(std::getline(fileStream, line)){
        fileContents += line + '\n';
    }

    fileStream.close();
    return fileContents;
}

void Lox::runFile(std::string path){
    
    std::string fileContents = readFile(path);
    run(fileContents);
    if(hadError){
        return;
    }

}

void Lox::runPrompt(){
    std::string line;
    while (true){
        std::cout << ">";
        std::getline(std::cin, line);
        if (line == ""){
            break;
        }
        // TODO
        run(line);
        hadError = false;
    }
}


void Lox::main(int argc, char* argv[]){
    if (argc > 2){
        std::cout << "Usage: jlox [script]" << "\n";
    } else if ( argc == 2) {
        if (strcmp(argv[1], "testParser") == 0){
            Test();
        }  else{
         runFile(argv[0]);
        }
    } else{
        runPrompt();
    }
    
}


int main(int argc, char* argv[]){
    Lox lox = Lox();
    lox.main(argc,argv);
}
