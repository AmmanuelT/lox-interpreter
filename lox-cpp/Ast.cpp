#include "Ast.h"

std::any LiteralExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitLiteralExpr(this);
};
std::any CallExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitCallExpr(this);
};
std::any BinaryExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitBinaryExpr(this);
};
std::any GroupingExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitGroupingExpr(this);
};
std::any UnaryExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitUnaryExpr(this);
};
std::any VariableExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitVariableExpr(this);
};
std::any AssignExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitAssignExpr(this);
};
std::any LogicalExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitLogicalExpr(this);
};
std::any FunctionStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitFunctionStmt(this);
};
std::any IfStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitIfStmt(this);
};
std::any WhileStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitWhileStmt(this);
};
std::any ExpressionStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitExpressionStmt(this);
};
std::any BlockStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitBlockStmt(this);
};
std::any PrintStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitPrintStmt(this);
};
std::any ReturnStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitReturnStmt(this);
};
std::any VarStmt::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitVarStmt(this);
};
