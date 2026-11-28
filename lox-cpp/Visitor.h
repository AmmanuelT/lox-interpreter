#ifndef VISITOR_H
#define VISITOR_H
#include <iostream>
#include <any>

class Expr;
class BinaryExpr;
class GroupingExpr;
class LiteralExpr;
class UnaryExpr;


class Visitor{
    public:
    virtual std::any visitUnaryExpr(const UnaryExpr* expr) const  = 0;
    // virtual R visitBinaryExpr(const BinaryExpr& expr);
    // virtual R visitGroupingExpr(const GroupingExpr& expr);
    virtual std::any visitLiteralExpr(const LiteralExpr* expr) const = 0;
};



#endif