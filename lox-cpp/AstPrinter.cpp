#include "Ast.h"
#include "Token.h"
#include "TokenType.h"
#include "AstPrinter.h"

std::string AstPrinter::print(const std::shared_ptr<Expr> expr) {
    return std::any_cast<std::string>(expr->accept(*this));
}

std::any AstPrinter::visitBinaryExpr(const BinaryExpr* expr) {
    std::vector<std::shared_ptr<Expr>> exprs = {expr->left, expr->right};
    std::string name = expr->op.lexeme;
    return parenthesize(exprs, name);
}


std::any AstPrinter::visitGroupingExpr(const GroupingExpr* expr) {
    std::vector<std::shared_ptr<Expr>> exprs = {expr->expression};
    std::string name = "group";
    return parenthesize(exprs, name);
}


std::any AstPrinter::visitLiteralExpr(const LiteralExpr* expr) {
    Token t = expr->value;
    return t.toString();
}

std::any AstPrinter::visitLogicalExpr(const LogicalExpr* expr) {
    return "";
}

std::any AstPrinter::visitUnaryExpr(const UnaryExpr* expr)  {
    std::vector<std::shared_ptr<Expr>> exprs = { expr->right};
    std::string name = expr->op.lexeme;
    return parenthesize( exprs, name);
}

std::any AstPrinter::visitVariableExpr(const VariableExpr* expr) {
    Token t = expr->name;
    return t.toString();
}

std::any AstPrinter::visitAssignExpr(const AssignExpr* expr) {
    return "";
}

std::string AstPrinter::parenthesize(const std::vector<std::shared_ptr<Expr>>& exprs, std::string name){
    std::string builder ;

    builder +=  "(";
    builder += name;
    for (std::shared_ptr<Expr> expr : exprs) {
        builder += " ";
        builder += std::any_cast<std::string>(expr->accept(*this));
    }
    builder += ")";

    return builder;
}

std::any AstPrinter::visitReturnStmt(const ReturnStmt* stmt) {
      return "";
};

std::any AstPrinter::visitPrintStmt(const PrintStmt* stmt) {
      return "";
};


std::any AstPrinter::visitVarStmt(const VarStmt* stmt){
    return "";
}

std::any AstPrinter::visitBlockStmt(const BlockStmt* stmt){
    return "";
}

std::any AstPrinter::visitIfStmt(const IfStmt* stmt) {
    return "";
}

std::any AstPrinter::visitWhileStmt(const WhileStmt* stmt) {
    return "";
}

std::any AstPrinter::visitFunctionStmt(const FunctionStmt* stmt) {
    return "";
}

std::any AstPrinter::visitExpressionStmt(const ExpressionStmt* stmt) {
    return stmt->expression->accept(*this);
};

std::any AstPrinter::visitCallExpr(const CallExpr* expr) {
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
