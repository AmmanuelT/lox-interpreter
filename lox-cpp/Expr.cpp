#include "Expr.h"

std::any BinaryExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitBinaryExpr(this);
};
std::any GroupingExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitGroupingExpr(this);
};
std::any LiteralExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitLiteralExpr(this);
};
std::any UnaryExpr::accept(std::shared_ptr<Visitor> visitor) const{
     return visitor->visitUnaryExpr(this);
};
