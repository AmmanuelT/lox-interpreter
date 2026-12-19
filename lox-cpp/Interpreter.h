#ifndef INTERPRETER_H
#define INTERPRETER_H
#include "Ast.h"
#include "Environment.h"
#include "LoxCallable.h"
#include "Token.h"
#include <any>
#include <exception>
#include "Environment.h"
#include <stdexcept>
#include <chrono>


class RuntimeException : public std::exception {
public:
    explicit RuntimeException(const Token& token, const std::string& message)
        : msg_(message), token(token) {}

    virtual const char* what() const noexcept override {
        return msg_.c_str();
    }

    std::string getMessage(){
      return msg_;
    }

    const Token& getToken(){
      return token;
    }
private:
    std::string msg_;
    const Token token;
};

class Interpreter : public Visitor{
  

  public:
  static std::shared_ptr<Environment> environment;
  static std::shared_ptr<Environment> globals;

  Interpreter(){};

  std::any evaluate(const std::shared_ptr<Expr> expr) const;

  std::any visitBinaryExpr(const BinaryExpr* expr) const override;
  
  std::any visitGroupingExpr(const GroupingExpr* expr) const override;
  
  std::any visitLogicalExpr(const LogicalExpr* expr) const override;

  std::any visitLiteralExpr(const LiteralExpr* expr) const override;

  std::any visitUnaryExpr(const UnaryExpr* expr) const override;

  std::any visitVariableExpr(const VariableExpr* expr) const override;
  
  std::any visitAssignExpr(const AssignExpr* expr) override;

  std::any visitPrintStmt(const PrintStmt* stmt) const override;
  
  std::any visitExpressionStmt(const ExpressionStmt* stmt) const override;

  std::any visitCallExpr(const CallExpr* expr) const override;

  std::any visitVarStmt(const VarStmt* stmt) override;

  std::any visitFunctionStmt(const FunctionStmt* stmt) override;

  std::any visitIfStmt(const IfStmt* stmt) const override;

  std::any visitWhileStmt(const WhileStmt* stmt) const override;

  std::any visitBlockStmt(const BlockStmt* stmt) override;

  std::any visitReturnStmt(const ReturnStmt* stmt) const override;

  void interpret(std::vector<std::shared_ptr<Stmt>> statements) const;

  void execute(std::shared_ptr<Stmt> stmt) const;

  void executeBlock(std::vector<std::shared_ptr<Stmt>> statements, std::shared_ptr<Environment> environment);

};

void Test();

#endif