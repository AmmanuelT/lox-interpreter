#ifndef AST_PRINTER
#define AST_PRINTER
#include "Ast.h"
#include <any>

class AstPrinter : public Visitor{
  public:
  //std::string visit(Expr* expr);
  AstPrinter(){};
  std::string print(const std::shared_ptr<Expr> expr) const;

  std::any visitBinaryExpr(const BinaryExpr* expr) const override;
  
  std::any visitGroupingExpr(const GroupingExpr* expr) const override;
  
  std::any visitLiteralExpr(const LiteralExpr* expr) const override;

  std::any visitLogicalExpr(const LogicalExpr* expr) const override;

  std::any visitUnaryExpr(const UnaryExpr* expr) const override;

  std::any visitVariableExpr(const VariableExpr* expr) const override;

  std::any visitCallExpr(const CallExpr* expr) const override;

  std::any visitAssignExpr(const AssignExpr* expr) override;

  std::any visitIfStmt(const IfStmt* stmt) const override;
  
  std::any visitWhileStmt(const WhileStmt* stmt) const override;

  std::any visitBlockStmt(const BlockStmt* stmt) override;

  std::any visitPrintStmt(const PrintStmt* stmt) const override;

  std::any visitExpressionStmt(const ExpressionStmt* stmt) const override;

  std::any visitVarStmt(const VarStmt* stmt) override;

  std::any visitFunctionStmt(const FunctionStmt* stmt) override;

  std::any visitReturnStmt(const ReturnStmt* stmt) const override;

  std::string parenthesize(const std::vector<std::shared_ptr<Expr>> & exprs, std::string name) const;



};

void Test();

#endif