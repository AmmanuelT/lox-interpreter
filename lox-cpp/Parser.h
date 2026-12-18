#ifndef PARSER_H
#define PARSER_H
#include "Token.h"
#include "Ast.h"

class ParserException : public std::exception {
public:
    explicit ParserException(const std::string& message)
        : msg_(message) {}

    virtual const char* what() const noexcept override {
        return msg_.c_str();
    }

private:
    std::string msg_;
};

class Parser{
    std::vector<Token> tokens;
    int current = 0;

    std::optional<std::shared_ptr<Stmt>> declaration();
    std::shared_ptr<Stmt> function();
    std::shared_ptr<Stmt> varDeclaration();
    std::shared_ptr<Stmt> statement();
    std::shared_ptr<Stmt> returnStatement();
    std::shared_ptr<Stmt> printStatement();
    std::shared_ptr<Stmt> expressionStatement();
    std::shared_ptr<Stmt> forStatement();
    std::shared_ptr<Stmt> ifStatement();
    std::shared_ptr<Stmt> whileStatement();
    std::vector<std::shared_ptr<Stmt>> block();
    std::shared_ptr<Expr> expression();
    std::shared_ptr<Expr> assignment();
    std::shared_ptr<Expr> orExpr();
    std::shared_ptr<Expr> andExpr();
    std::shared_ptr<Expr> equality();
    std::shared_ptr<Expr> comparison();
    std::shared_ptr<Expr> term();
    std::shared_ptr<Expr> factor();
    std::shared_ptr<Expr> unary();
    std::shared_ptr<Expr> call();
    std::shared_ptr<Expr> finishCall(std::shared_ptr<Expr> callee);
    std::shared_ptr<Expr> primary();
    
    bool match(std::vector<TokenType> types);
    bool check(TokenType type);
    bool isAtEnd();
    Token advance();
    Token peek();
    Token previous();
    ParserException error(Token token, std::string message);
    Token consume(TokenType type, std::string message);
    void synchronize();
    public:
    Parser(std::vector<Token> tokens):
    tokens(tokens)
    {};
    std::vector<std::shared_ptr<Stmt>> parse();
};

#endif