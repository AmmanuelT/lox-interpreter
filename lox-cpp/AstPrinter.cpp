#include "Ast.h"
#include "Token.h"
#include "TokenType.h"
#include "AstPrinter.h"

std::string AstPrinter::print(const std::shared_ptr<Expr> expr) const{
    std::shared_ptr<Visitor> visitor = std::make_shared<AstPrinter>(*this);;
    return std::any_cast<std::string>(expr->accept(visitor));
}

std::any AstPrinter::visitBinaryExpr(const BinaryExpr* expr) const{
    std::vector<std::shared_ptr<Expr>> exprs = {expr->left, expr->right};
    std::string name = expr->op.lexeme;
    return parenthesize(exprs, name);
}


std::any AstPrinter::visitGroupingExpr(const GroupingExpr* expr) const{
    std::vector<std::shared_ptr<Expr>> exprs = {expr->expression};
    std::string name = "group";
    return parenthesize(exprs, name);
}


std::any AstPrinter::visitLiteralExpr(const LiteralExpr* expr) const{
    Token t = expr->value;
    return t.toString();
}

std::any AstPrinter::visitLogicalExpr(const LogicalExpr* expr) const{
    return "";
}

std::any AstPrinter::visitUnaryExpr(const UnaryExpr* expr)  const{
    std::vector<std::shared_ptr<Expr>> exprs = { expr->right};
    std::string name = expr->op.lexeme;
    return parenthesize( exprs, name);
}

std::any AstPrinter::visitVariableExpr(const VariableExpr* expr) const {
    Token t = expr->name;
    return t.toString();
}

std::any AstPrinter::visitAssignExpr(const AssignExpr* expr) {
    return "";
}

std::string AstPrinter::parenthesize(const std::vector<std::shared_ptr<Expr>>& exprs, std::string name)const{
    std::string builder ;
    std::shared_ptr<Visitor> visitor = std::make_shared<AstPrinter>(*this);

    builder +=  "(";
    builder += name;
    for (std::shared_ptr<Expr> expr : exprs) {
        builder += " ";
        builder += std::any_cast<std::string>(expr->accept(visitor));
    }
    builder += ")";

    return builder;
}

std::any AstPrinter::visitReturnStmt(const ReturnStmt* stmt) const {
      return "";
};

std::any AstPrinter::visitPrintStmt(const PrintStmt* stmt) const {
      return "";
};


std::any AstPrinter::visitVarStmt(const VarStmt* stmt){
    return "";
}

std::any AstPrinter::visitBlockStmt(const BlockStmt* stmt){
    return "";
}

std::any AstPrinter::visitIfStmt(const IfStmt* stmt) const{
    return "";
}

std::any AstPrinter::visitWhileStmt(const WhileStmt* stmt) const{
    return "";
}

std::any AstPrinter::visitFunctionStmt(const FunctionStmt* stmt) {
    return "";
}

std::any AstPrinter::visitExpressionStmt(const ExpressionStmt* stmt) const {
    std::shared_ptr<Visitor> visitor = std::make_shared<AstPrinter>(*this);
    return stmt->expression->accept(visitor);
};

std::any AstPrinter::visitCallExpr(const CallExpr* expr) const {
    return "";
}

void Test() {
    std::shared_ptr<Expr> expression;
    expression.reset((new BinaryExpr(
        std::make_shared<UnaryExpr>(
            Token(MINUS, "-", "", 1),
            std::make_shared<LiteralExpr>(Token(NUMBER,"123", 123, 0))),
        Token(STAR, "*", "", 1),
        std::make_shared<GroupingExpr>(
            std::make_shared<LiteralExpr>(Token(NUMBER,"45.67", 45.67, 1))))));
    
    AstPrinter printer = AstPrinter();
    std::cout << printer.print(expression) << std::endl;
}
