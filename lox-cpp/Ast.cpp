#include "Ast.h"

std::any LiteralExpr::accept(Visitor& visitor) {
     return visitor.visitLiteralExpr(this);
};
std::any CallExpr::accept(Visitor& visitor) {
     return visitor.visitCallExpr(this);
};
std::any BinaryExpr::accept(Visitor& visitor) {
     return visitor.visitBinaryExpr(this);
};
std::any GroupingExpr::accept(Visitor& visitor) {
     return visitor.visitGroupingExpr(this);
};
std::any UnaryExpr::accept(Visitor& visitor) {
     return visitor.visitUnaryExpr(this);
};
std::any VariableExpr::accept(Visitor& visitor) {
     return visitor.visitVariableExpr(this);
};
std::any AssignExpr::accept(Visitor& visitor) {
     return visitor.visitAssignExpr(this);
};
std::any LogicalExpr::accept(Visitor& visitor) {
     return visitor.visitLogicalExpr(this);
};
std::any FunctionStmt::accept(Visitor& visitor) {
     return visitor.visitFunctionStmt(this);
};
std::any IfStmt::accept(Visitor& visitor) {
     return visitor.visitIfStmt(this);
};
std::any WhileStmt::accept(Visitor& visitor) {
     return visitor.visitWhileStmt(this);
};
std::any ExpressionStmt::accept(Visitor& visitor) {
     return visitor.visitExpressionStmt(this);
};
std::any BlockStmt::accept(Visitor& visitor) {
     return visitor.visitBlockStmt(this);
};
std::any PrintStmt::accept(Visitor& visitor) {
     return visitor.visitPrintStmt(this);
};
std::any ReturnStmt::accept(Visitor& visitor) {
     return visitor.visitReturnStmt(this);
};
std::any VarStmt::accept(Visitor& visitor) {
     return visitor.visitVarStmt(this);
};
