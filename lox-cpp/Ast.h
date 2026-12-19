#ifndef AST_H
#define AST_H
#include "Token.h"
#include <any>
#include <optional>
class Visitor; 

class Expr {
    public:
    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;
};

class LogicalExpr : public Expr{
    public:
    const std::shared_ptr<Expr> left;
    const Token op;
    const std::shared_ptr<Expr> right;
    LogicalExpr(std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right):
    left(left), op(op), right(right)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class AssignExpr : public Expr{
    public:
    const Token name;
    const std::shared_ptr<Expr> value;
    AssignExpr(Token name, std::shared_ptr<Expr> value):
    name(name), value(value)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class VariableExpr : public Expr{
    public:
    const Token name;
    VariableExpr(Token name):
    name(name)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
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

class CallExpr : public Expr{
    public:
    const std::shared_ptr<Expr> callee;
    const Token paren;
    const std::vector<std::shared_ptr<Expr>> arguments;
    CallExpr(std::shared_ptr<Expr> callee, Token paren, std::vector<std::shared_ptr<Expr>> arguments):
    callee(callee), paren(paren), arguments(arguments)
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





class Stmt {
    public:
    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;
};

class VarStmt : public Stmt{
    public:
    const Token name;
    const std::shared_ptr<Expr> initializer;
    VarStmt(Token name, std::shared_ptr<Expr> initializer):
    name(name), initializer(initializer)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class ReturnStmt : public Stmt{
    public:
    const Token keyword;
    const std::optional<std::shared_ptr<Expr>> value;
    ReturnStmt(Token keyword, std::optional<std::shared_ptr<Expr>> value):
    keyword(keyword), value(value)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class PrintStmt : public Stmt{
    public:
    const std::shared_ptr<Expr> expression;
    PrintStmt(std::shared_ptr<Expr> expression):
    expression(expression)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class BlockStmt : public Stmt{
    public:
    const std::vector<std::shared_ptr<Stmt>> statements;
    BlockStmt(std::vector<std::shared_ptr<Stmt>> statements):
    statements(statements)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class ExpressionStmt : public Stmt{
    public:
    const std::shared_ptr<Expr> expression;
    ExpressionStmt(std::shared_ptr<Expr> expression):
    expression(expression)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class WhileStmt : public Stmt{
    public:
    const std::shared_ptr<Expr> condition;
    const std::shared_ptr<Stmt> body;
    WhileStmt(std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> body):
    condition(condition), body(body)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class IfStmt : public Stmt{
    public:
    const std::shared_ptr<Expr> condition;
    const std::shared_ptr<Stmt> thenBranch;
    const std::optional<std::shared_ptr<Stmt>> elseBranch;
    IfStmt(std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> thenBranch, std::optional<std::shared_ptr<Stmt>> elseBranch):
    condition(condition), thenBranch(thenBranch), elseBranch(elseBranch)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};

class FunctionStmt : public Stmt{
    public:
    const Token name;
    const std::vector<Token> params;
    const std::vector<std::shared_ptr<Stmt>> body;
    FunctionStmt(Token name, std::vector<Token> params, std::vector<std::shared_ptr<Stmt>> body):
    name(name), params(params), body(body)
    {}
    std::any accept(std::shared_ptr<Visitor> visitor) const  override;
};





class Visitor{
   public:
    virtual std::any visitLiteralExpr(const LiteralExpr* expr) const = 0;
    virtual std::any visitCallExpr(const CallExpr* expr) const = 0;
    virtual std::any visitBinaryExpr(const BinaryExpr* expr) const = 0;
    virtual std::any visitGroupingExpr(const GroupingExpr* expr) const = 0;
    virtual std::any visitUnaryExpr(const UnaryExpr* expr) const = 0;
    virtual std::any visitVariableExpr(const VariableExpr* expr) const = 0;
    virtual std::any visitAssignExpr(const AssignExpr* expr) = 0;
    virtual std::any visitLogicalExpr(const LogicalExpr* expr) const = 0;
    virtual std::any visitFunctionStmt(const FunctionStmt* stmt) = 0;
    virtual std::any visitIfStmt(const IfStmt* stmt) const = 0;
    virtual std::any visitWhileStmt(const WhileStmt* stmt) const = 0;
    virtual std::any visitExpressionStmt(const ExpressionStmt* stmt) const = 0;
    virtual std::any visitBlockStmt(const BlockStmt* stmt) = 0;
    virtual std::any visitPrintStmt(const PrintStmt* stmt) const = 0;
    virtual std::any visitReturnStmt(const ReturnStmt* stmt) const = 0;
    virtual std::any visitVarStmt(const VarStmt* stmt) = 0;
};

#endif