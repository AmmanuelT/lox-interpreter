#ifndef AST_PRINTER
#define AST_PRINTER
#include "Ast.h"
#include <any>

class AstPrinter : public Visitor{
  public:
  //std::string visit(Expr* expr);
  AstPrinter(){};
  std::string print(const std::shared_ptr<Expr> expr);

  std::any visitBinaryExpr(const BinaryExpr* expr) override;
  
  std::any visitGroupingExpr(const GroupingExpr* expr) override;
  
  std::any visitLiteralExpr(const LiteralExpr* expr) override;

  std::any visitLogicalExpr(const LogicalExpr* expr) override;

  std::any visitUnaryExpr(const UnaryExpr* expr) override;

  std::any visitVariableExpr(const VariableExpr* expr) override;

  std::any visitCallExpr(const CallExpr* expr) override;

  std::any visitAssignExpr(const AssignExpr* expr) override;

  std::any visitIfStmt(const IfStmt* stmt) override;
  
  std::any visitWhileStmt(const WhileStmt* stmt) override;

  std::any visitBlockStmt(const BlockStmt* stmt) override;

  std::any visitPrintStmt(const PrintStmt* stmt) override;

  std::any visitExpressionStmt(const ExpressionStmt* stmt) override;

  std::any visitVarStmt(const VarStmt* stmt) override;

  std::any visitFunctionStmt(const FunctionStmt* stmt) override;

  std::any visitReturnStmt(const ReturnStmt* stmt) override;

  std::string parenthesize(const std::vector<std::shared_ptr<Expr>> & exprs, std::string name);



};

void Test();

#endif