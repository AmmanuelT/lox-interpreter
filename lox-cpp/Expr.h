#ifndef EXPR_H
#define EXPR_H
#include "Stmt.h"
#include "Token.h"
#include <any>

class Visitor; 

class Expr {
    public:
    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;
};

class UnaryExpr : public Expr{
    public:
    const Token op;
    const std::shared_ptr<Expr> right;
    UnaryExpr(Token op, std::shared_ptr<Expr> right):
    op(op), right(right)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class GroupingExpr : public Expr{
    public:
    const std::shared_ptr<Expr> expression;
    GroupingExpr(std::shared_ptr<Expr> expression):
    expression(expression)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class LiteralExpr : public Expr{
    public:
    const Token value;
    LiteralExpr(Token value):
    value(value)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class BinaryExpr : public Expr{
    public:
    const std::shared_ptr<Expr> left;
    const Token op;
    const std::shared_ptr<Expr> right;
    BinaryExpr(std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right):
    left(left), op(op), right(right)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};



class Visitor{
   public:
    virtual std::any visitUnaryExpr(const UnaryExpr* expr) const = 0;
    virtual std::any visitGroupingExpr(const GroupingExpr* expr) const = 0;
    virtual std::any visitLiteralExpr(const LiteralExpr* expr) const = 0;
    virtual std::any visitBinaryExpr(const BinaryExpr* expr) const = 0;
    virtual std::any visitPrintStmt(const PrintStmt* stmt) const = 0;
    virtual std::any visitExpressionStmt(const ExpressionStmt* stmt) const = 0;
};



#endif