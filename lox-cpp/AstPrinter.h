#ifndef AST_PRINTER
#define AST_PRINTER

#include <iostream>
#include "Visitor.h"
#include <any>

class AstPrinter : public Visitor{
  public:
  //std::string visit(Expr* expr);
  AstPrinter(){};
  std::string print(const std::shared_ptr<Expr> expr) const;

//   std::string visitBinaryExpr(const BinaryExpr& expr) const;
  
//   std::string visitGroupingExpr(const GroupingExpr& expr);

  
  std::any visitLiteralExpr(const LiteralExpr* expr) const  override;

  std::any visitUnaryExpr(const UnaryExpr* expr) const  override;

  std::string parenthesize(const std::vector<std::shared_ptr<Expr>> & exprs, std::string name) const;

};

void Test();

#endif