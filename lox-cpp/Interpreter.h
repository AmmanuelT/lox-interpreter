#ifndef INTERPRETER_H
#define INTERPRETER_H
#include "Ast.h"
#include "Environment.h"
#include "Token.h"
#include <any>
#include <exception>
#include <memory>
#include "Environment.h"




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
  std::map<const Expr*, int> locals;

  std::any lookUpVariable(Token name, const Expr* expr);
  Interpreter(){};
  void resolve(const Expr* expr, int depth);

  std::any evaluate(const std::shared_ptr<Expr> expr);

  std::any visitBinaryExpr(const BinaryExpr* expr) override;
  
  std::any visitGroupingExpr(const GroupingExpr* expr) override;
  
  std::any visitLogicalExpr(const LogicalExpr* expr) override;

  std::any visitLiteralExpr(const LiteralExpr* expr) override;

  std::any visitUnaryExpr(const UnaryExpr* expr) override;

  std::any visitVariableExpr(const VariableExpr* expr) override;
  
  std::any visitAssignExpr(const AssignExpr* expr) override;

  std::any visitPrintStmt(const PrintStmt* stmt) override;
  
  std::any visitExpressionStmt(const ExpressionStmt* stmt) override;

  std::any visitCallExpr(const CallExpr* expr) override;

  std::any visitVarStmt(const VarStmt* stmt) override;

  std::any visitFunctionStmt(const FunctionStmt* stmt) override;

  std::any visitIfStmt(const IfStmt* stmt) override;

  std::any visitWhileStmt(const WhileStmt* stmt) override;

  std::any visitBlockStmt(const BlockStmt* stmt) override;

  std::any visitReturnStmt(const ReturnStmt* stmt) override;

  void interpret(std::vector<std::shared_ptr<Stmt>> statements);

  void execute(std::shared_ptr<Stmt> stmt);

  void executeBlock(std::vector<std::shared_ptr<Stmt>> statements, std::shared_ptr<Environment> environment);

};

void Test();

#endif