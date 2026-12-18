#include "Parser.h"
#include "Ast.h"
#include "Token.h"
#include "TokenType.h"
#include "lox.h"
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>



std::optional<std::shared_ptr<Stmt>> Parser::declaration() {

    try{
        if (match({VAR})) return varDeclaration();
        if (match({FUN})) return function();
        return statement();
    }catch (ParserException error){
        synchronize();
        return std::nullopt;
    }

}

std::shared_ptr<Stmt> Parser::function(){
    advance();
    Token name = consume(IDENTIFIER, "Expected function name.");
    consume(LEFT_PAREN, "Expect '(' after function name.");
    std::vector<Token> parameters;
    if (!check(RIGHT_PAREN)) {
      do {
        if (parameters.size() >= 255) {
          error(peek(), "Can't have more than 255 parameters.");
        }
        
        if (parameters.size() > 0) {
          consume(COMMA, "Expect ',' afterparameter name.");
        }
        parameters.push_back(
            consume(IDENTIFIER, "Expect parameter name."));
            
      } while (match({COMMA}));
    }
    consume(RIGHT_PAREN, "Expect ')' after parameters.");

    consume(LEFT_BRACE, "Expect '{' before body.");
    std::vector<std::shared_ptr<Stmt>> body = block();
    std::shared_ptr<Stmt> stmt;
    stmt.reset(new FunctionStmt(name, parameters, body));
    return stmt;
  }



std::shared_ptr<Stmt> Parser::varDeclaration(){
    advance();
    Token name = consume(IDENTIFIER, "Expected variable name.");
    std::shared_ptr<Expr> initializer;
    if(match({EQUAL})){
        advance();
        initializer = expression();
    }
    consume(SEMICOLON, "Expect ';' after variable declaration.");
    std::shared_ptr<Stmt> stmt;
    stmt.reset(new VarStmt(name, initializer));
    return stmt;
}

std::shared_ptr<Stmt> Parser::statement() {
    if (match({PRINT})) return printStatement();
    if (match({RETURN})) return returnStatement();
    if (match({LEFT_BRACE})){
        advance();
        std::shared_ptr<Stmt> blck;
        blck.reset(new BlockStmt(block()));
        return blck;
    }
    if (match({IF})) return ifStatement();
    if (match({WHILE})) return whileStatement();
    if (match({FOR})) return forStatement();
    return expressionStatement();
}

std::shared_ptr<Stmt> Parser::returnStatement(){
    Token keyword = advance(); // consume return
    std::shared_ptr<Expr> value;
    if(!match({SEMICOLON})){
        value = expression();
    }

    consume(SEMICOLON, "Expect ';' after return value.");
    std::shared_ptr<Stmt> stmt;
    stmt.reset(new ReturnStmt(keyword, value));
    return stmt;
}


std::shared_ptr<Stmt> Parser::forStatement(){
    advance();
    consume(LEFT_PAREN, "Expected '(' after for.");

    std::optional<std::shared_ptr<Stmt>> initializer;
    if(!match({SEMICOLON})){
        if(match({VAR})){
             initializer = varDeclaration();
        } else {
             initializer = expressionStatement();
        }
    }

    std::optional<std::shared_ptr<Expr>> condition;
    if(!match({SEMICOLON})){
        condition = expression();
    }
    consume(SEMICOLON, "Expected ';' after condition");

    std::optional<std::shared_ptr<Expr>> increment;
    if(!match({SEMICOLON})){
        increment = expression();
    }
    consume(RIGHT_PAREN, "Expected ')'");

    std::shared_ptr<Stmt> body = statement();

    if(increment.has_value()){
        std::shared_ptr<Stmt> incr;
        incr.reset(new ExpressionStmt(increment.value()));
        std::vector<std::shared_ptr<Stmt>> newBody = {body, incr};
        body.reset(new BlockStmt(newBody));
    }

    if(condition.has_value()){
        body.reset(new WhileStmt(condition.value(), body));
    }

    if(initializer.has_value()){
        std::vector<std::shared_ptr<Stmt>> newBody = {initializer.value(), body};
        body.reset(new BlockStmt(newBody));
    }

    return body;
}

std::shared_ptr<Stmt> Parser::ifStatement() {
    std::shared_ptr<Stmt> stmt;
    advance();
    consume(LEFT_PAREN, "Expected '(' after if.");
    std::shared_ptr<Expr> condition = expression();
    consume(RIGHT_PAREN, "Expected ')' after if condition.");
    std::shared_ptr<Stmt> thenBranch = statement();
    std::shared_ptr<Stmt> elseBranch;
    if(match({ELSE})){
        advance();
        elseBranch = statement();
        stmt.reset(new IfStmt(condition, thenBranch, elseBranch));
        return stmt;
    }
    stmt.reset(new IfStmt(condition, thenBranch, elseBranch));
    return stmt;
}

std::shared_ptr<Stmt> Parser::whileStatement() {
    std::shared_ptr<Stmt> stmt;
    advance();
    consume(LEFT_PAREN, "Expected '(' after while.");
    std::shared_ptr<Expr> condition = expression();
    consume(RIGHT_PAREN, "Expected ')' after while condition.");
    std::shared_ptr<Stmt> body = statement();
    stmt.reset(new WhileStmt(condition, body));
    return stmt;
}

std::vector<std::shared_ptr<Stmt>>Parser::block() {
    std::vector<std::shared_ptr<Stmt>> statements;

    while (!match({RIGHT_BRACE}) and !isAtEnd()) {
        std::optional<std::shared_ptr<Stmt>> stmt = declaration();
        if(stmt.has_value()){
            statements.push_back(stmt.value());
        }   
    }
    consume(RIGHT_BRACE, "Expect '}' after block.");
    return statements;

}

std::shared_ptr<Stmt> Parser::printStatement() {
    advance();
    std::shared_ptr<Expr> value = expression();
    consume(SEMICOLON, "Expect ';' after value.");
    std::shared_ptr<Stmt> stmt;
    stmt.reset(new PrintStmt(value));
    return stmt;
}

std::shared_ptr<Stmt> Parser::expressionStatement() {
    std::shared_ptr<Expr> expr = expression();
    consume(SEMICOLON, "Expect ';' after expression.");
    std::shared_ptr<Stmt> stmt;
    stmt.reset(new ExpressionStmt(expr));
    return stmt;
}


std::shared_ptr<Expr> Parser::expression(){
    return assignment();
}

std::shared_ptr<Expr> Parser::assignment(){
    std::shared_ptr<Expr> expr = orExpr();

    if(match({EQUAL})){
       advance();
       std::shared_ptr<Expr> value = comparison();

       if(typeid(*expr) == typeid(VariableExpr)){
        Token name = std::static_pointer_cast<VariableExpr>(expr)->name;
        std::shared_ptr<Expr> assignment;
        assignment.reset(new AssignExpr(name, value));
        return assignment;
       }
    }

    return expr;
}

std::shared_ptr<Expr> Parser::orExpr(){
    std::shared_ptr<Expr> expr = andExpr();

    while (match({OR})){
        Token op = advance();
        std::shared_ptr<Expr> right = andExpr();
        expr.reset(new LogicalExpr(expr, op, right));
    }
    return expr;
}

std::shared_ptr<Expr> Parser::andExpr(){
    std::shared_ptr<Expr> expr = equality();

    while (match({AND})){
        Token op = advance();
        std::shared_ptr<Expr> right = equality();
        expr.reset(new LogicalExpr(expr, op, right));
    }
    return expr;
}

std::shared_ptr<Expr> Parser::equality(){
    std::shared_ptr<Expr> expr = comparison();

    while(match({BANG_EQUAL, EQUAL_EQUAL})){
        Token op = advance();
        std::shared_ptr<Expr> right = comparison();
        expr.reset(new BinaryExpr(expr, op, right));
    }

    return expr;
}

std::shared_ptr<Expr> Parser::comparison(){
    std::shared_ptr expr = term();
    while(match({GREATER, GREATER_EQUAL, LESS, LESS_EQUAL})){
        Token op = advance();
        std::shared_ptr<Expr> right = term();
        expr.reset(new BinaryExpr(expr, op, right));
    }

    return expr;
}

std::shared_ptr<Expr> Parser::term(){
    std::shared_ptr<Expr> expr = factor();
    while(match({PLUS, MINUS})){
        Token op = advance();
        std::shared_ptr<Expr> right = factor();
        expr.reset(new BinaryExpr(expr, op, right));
    }

    return expr;
}

std::shared_ptr<Expr> Parser::factor(){
    std::shared_ptr<Expr> expr = unary();
    while(match({SLASH, STAR})){
        Token op = advance();
        std::shared_ptr<Expr> right = unary();
        expr.reset(new BinaryExpr(expr, op, right));
    }

    return expr;
}

std::shared_ptr<Expr> Parser::unary(){

    std::shared_ptr<Expr> expr;
    if(match({BANG, MINUS})){
        Token op = advance();
        std::shared_ptr<Expr> right = unary();
        expr.reset(new UnaryExpr(op, right));
        return expr;
    }

    return call();
}

std::shared_ptr<Expr> Parser::call(){
    std::shared_ptr<Expr> expr = primary();

    while (true) { 
      if (match({LEFT_PAREN})) {
        advance();
        expr = finishCall(expr);
      } else {
        break;
      }
    }

    return expr;
}


std::shared_ptr<Expr> Parser::finishCall(std::shared_ptr<Expr> callee){

    std::vector<std::shared_ptr<Expr>> arguments;
    if(!match({RIGHT_PAREN})){
        do {
            if (arguments.size() >= 255) {
                error(peek(), "Can't have more than 255 arguments.");
            }
            if (arguments.size() > 0){
                consume(COMMA, "Expected Comma after arguments.");
            }
            arguments.push_back(expression());
        } while (match({COMMA}));
    }
    Token paren = consume(RIGHT_PAREN, "Expected ')' after arguments.");
    std::shared_ptr<Expr> expr;
    expr.reset(new CallExpr(callee, paren, arguments));
    return expr;
}


std::shared_ptr<Expr> Parser::primary(){

    std::shared_ptr<Expr> expr;
    switch(peek().type){
        case IDENTIFIER:
            expr.reset(new VariableExpr(consume(IDENTIFIER, "Expect expression.")));
            return expr;
        case NUMBER:
            expr.reset(new LiteralExpr(consume(NUMBER, "Expect expression.")));
            return expr;
        case STRING:
            expr.reset(new LiteralExpr(consume(STRING, "Expect expression.")));
            return expr;
        case TRUE:
            expr.reset(new LiteralExpr(consume(TRUE, "Expect expression.")));
            return expr;
        case FALSE:
            expr.reset(new LiteralExpr(consume(FALSE, "Expect expression.")));
            return expr;
        case NIL:
            expr.reset(new LiteralExpr(consume(NIL, "Expect expression.")));
            return expr;
        case LEFT_PAREN:
            expr = expression();
            consume(RIGHT_PAREN, "Expect ')' after expression.");
            expr.reset(new GroupingExpr(expr));
            return expr;
        default:
            throw error(peek(), "Expect expression.");
        
        
    }
    
}

Token Parser::consume(TokenType type, std::string message) {
    if (check(type)) return advance();

    throw error(peek(), message);
}

ParserException Parser::error(Token token, std::string message){
    Lox::error(token.line, message);
    return ParserException(message);
}

void Parser::synchronize(){
    advance();

    while (!isAtEnd()) {
        if (previous().type == SEMICOLON) return;

        switch (peek().type) {
        case CLASS:
        case FUN:
        case VAR:
        case FOR:
        case IF:
        case WHILE:
        case PRINT:
        case RETURN:
            return;
        default:
             advance();
        }

       
    }
}
  
bool Parser::match(std::vector<TokenType> types) {
    for(TokenType type : types){
        if(check(type)){
            return true;
        }
    }
    return false;
}

bool Parser::check(TokenType type){
    if(isAtEnd()) return false;
    return peek().type == type;
}

Token Parser::advance(){
    if(!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd(){
    return peek().type == EOF_;
}

Token Parser::peek(){
    return tokens[current];
}

Token Parser::previous(){
    return tokens[current - 1];
}

std::vector<std::shared_ptr<Stmt>> Parser::parse() {
    std::vector<std::shared_ptr<Stmt>> statements;

    while (!isAtEnd()) {
        std::optional<std::shared_ptr<Stmt>> stmt = declaration();
        if(stmt.has_value()){
            statements.push_back(stmt.value());
        }
        
    }

    return statements; 
}