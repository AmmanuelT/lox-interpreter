#include "Ast.h"
#include "Environment.h"
#include "NativeCallable.h"
#include "Token.h"
#include "TokenType.h"
#include <any>
#include <memory>
#include <string>
#include <vector>
#include "Interpreter.h"
#include "lox.h"
#include "LoxCallable.h"
#include "LoxFunction.h"
#include "Return.h"

std::shared_ptr<Environment> Interpreter::globals = std::make_shared<Environment>();
std::shared_ptr<Environment> Interpreter::environment = globals;


void Interpreter::resolve(const Expr* expr, int depth){
    locals[expr] = depth;
}

std::any Interpreter::lookUpVariable(Token name, const Expr* expr){
  if (locals.find(expr) != locals.end()) {
    int distance = locals.find(expr)->second;
    return environment->getAT(distance, name.lexeme);
  } else {
    return Interpreter::globals->get(name);
  }
}

bool isTruthy(std::any object) {
    if (object.type() == typeid(std::string)){
        std::string value = std::any_cast<std::string>(object);
        if(value == ""){
            return false;
        }
        return true;
    } else if (object.type() == typeid(double)){
        double value = std::any_cast<double>(object);
        if(value == 0){
            return false;
        }
        return true;
    } else if (object.type() == typeid(bool)){
        bool value = std::any_cast<bool>(object);
        if(!value){
            return false;
        }
        return true;
    };
    return false;
}

bool isEqual(std::any right, std::any left){
    if (left.type() == typeid(std::string) && right.type() == typeid(std::string)){
        return std::any_cast<std::string>(left) == std::any_cast<std::string>(right);
    } else if (left.type() == typeid(double) && right.type() == typeid(double)){
        return std::any_cast<double>(left) == std::any_cast<double>(right);
    } else if (left.type() == typeid(bool) && right.type() == typeid(bool)){
        return std::any_cast<bool>(left) == std::any_cast<bool>(right);
    };
    return false;
}

void checkNumberOperand(Token op, std::any object) {
    if(object.type() == typeid(double)) return;
    throw RuntimeException(op, "Operand must be a number.");
}

void checkNumberOperands(Token op,std::any left, std::any right) {
    if(left.type() == typeid(double) && right.type() == typeid(double)) return;
    throw RuntimeException(op, "Operands must be numbers.");
}



std::string stringify(std::any value){
      if (value.type() == typeid(std::string)){
        return std::any_cast<std::string>(value);
      } else if (value.type() == typeid(bool)){
        return std::to_string(std::any_cast<bool>(value));
      } else if (value.type() == typeid(double)){
        return std::to_string(std::any_cast<double>(value));
      } else if (value.type() == typeid(LoxFunction)){
        return std::any_cast<LoxFunction>(value).toString();
      } else if (!value.has_value()){
        return "nil";
      } else {
         return "stringify not implimented for type";
      }
}

void Interpreter::execute(std::shared_ptr<Stmt> stmt) {
  stmt->accept(*this);
}

void Interpreter::executeBlock(std::vector<std::shared_ptr<Stmt>> statements, std::shared_ptr<Environment> environment){
    std::shared_ptr<Environment> previous = Interpreter::environment;
    Interpreter::environment = environment;
    try {
        for (std::shared_ptr<Stmt> statement : statements) {
          execute(statement);
        }
    } catch (RuntimeException error) {
        Lox lox;
        lox.runtimeError(error);
    }
    Interpreter::environment = previous;

}
  
std::any Interpreter::evaluate(const std::shared_ptr<Expr> expr) {
  return expr->accept(*this);
}

std::any Interpreter::visitAssignExpr(const AssignExpr* expr){
    Token name = expr->name;
    std::any value = evaluate(expr->value);
    environment->assign(name, value);

    std::any resp;
    return value;
}

std::any Interpreter::visitFunctionStmt(const FunctionStmt* stmt) {
    LoxFunction function = LoxFunction(*stmt,Interpreter::environment);
    environment->define(stmt->name.lexeme, function);
    std::any resp;
    return resp;
}

std::any Interpreter::visitIfStmt(const IfStmt* stmt) {

  if(isTruthy(evaluate(stmt->condition))){
    execute(stmt->thenBranch);
  } else if (stmt->elseBranch.has_value()){
    std::shared_ptr<Stmt> el = stmt->elseBranch.value();
    execute(el);
  }

  std::any resp;
  return resp;
}

std::any Interpreter::visitWhileStmt(const WhileStmt* stmt) {

  while(isTruthy(evaluate(stmt->condition))){
    execute(stmt->body);
  }
  std::any resp;
  return resp;
}

std::any Interpreter::visitBlockStmt(const BlockStmt* stmt) {
    std::shared_ptr<Environment> env = std::make_shared<Environment>(Interpreter::environment);
    std::shared_ptr<Environment> environment = std::make_shared<Environment>(env);
    executeBlock(stmt->statements, environment);
    std::any resp;
    return resp;
}



std::any Interpreter::visitVarStmt(const VarStmt* stmt) {
    std::string name = stmt->name.lexeme;
    std::any value = evaluate(stmt->initializer);
    environment->define(name, value);

    std::any resp;
    return resp;
}

std::any Interpreter::visitExpressionStmt(const ExpressionStmt* stmt) {
  evaluate(stmt->expression);
  return "";
}

  std::any Interpreter::visitPrintStmt(const PrintStmt* stmt) {
  std::any value = evaluate(stmt->expression);
  std::cout << stringify(value) << std::endl;
  return "";
}
  

std::any Interpreter::visitLogicalExpr(const LogicalExpr* expr) {
  std::any left = evaluate(expr->left);

  if (expr->op.type == OR) {
    if (isTruthy(left)) return left;
  } else {
    if (!isTruthy(left)) return left;
  }

  return evaluate(expr->right);
}

std::any Interpreter::visitBinaryExpr(const BinaryExpr* expr) {
    std::any left = evaluate(expr->left);
    std::any right = evaluate(expr->right); 

    switch (expr->op.type) {
      case GREATER:
         checkNumberOperands(expr->op, left, right);
         return  std::make_any<bool>(std::any_cast<double>(left) > std::any_cast<double>(right));
      case GREATER_EQUAL:
         checkNumberOperands(expr->op, left, right);
         return  std::make_any<bool>(std::any_cast<double>(left) <= std::any_cast<double>(right));
      case LESS:
         checkNumberOperands(expr->op, left, right);
         return  std::make_any<bool>(std::any_cast<double>(left) < std::any_cast<double>(right));
      case LESS_EQUAL:
         checkNumberOperands(expr->op, left, right);
         return  std::make_any<bool>(std::any_cast<double>(left) <= std::any_cast<double>(right));
      case BANG_EQUAL: return std::make_any<bool>(!isEqual(left, right));
      case EQUAL_EQUAL: return  std::make_any<bool>(isEqual(left, right));
      case MINUS:
        checkNumberOperands(expr->op, left, right);
        return  std::make_any<double>(std::any_cast<double>(left) - std::any_cast<double>(right));
      case SLASH:
        checkNumberOperands(expr->op, left, right);
        return  std::make_any<double>(std::any_cast<double>(left) / std::any_cast<double>(right));
      case STAR:
        checkNumberOperands(expr->op, left, right);
        return  std::make_any<double>(std::any_cast<double>(left) * std::any_cast<double>(right));
      case PLUS:
        if (left.type() == typeid(double) && right.type() == typeid(double)) {
          return  std::make_any<double>(std::any_cast<double>(left) + std::any_cast<double>(right));
        } 
        if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
          return std::make_any<std::string>(std::any_cast<std::string>(left) + std::any_cast<std::string>(right));
        }
        throw RuntimeException(expr->op, "Operands must be two numbers or two strings.");
        break;
    
      default:
        return std::make_any<std::string>("");
    }

     return std::make_any<std::string>("");

}

std::any Interpreter::visitCallExpr(const CallExpr* expr) {
    std::any callee = evaluate(expr->callee);

    std::vector<std::any> arguments;
    for (std::shared_ptr<Expr> argument : expr->arguments) {
      arguments.push_back(evaluate(argument));
    }

    // if (typeid(callee) == typeid(NativeTime)){
    //    std::shared_ptr<LoxCallable> func; 
    //    func.reset( new NativeTime());
    // }


    std::shared_ptr<LoxFunction> function = std::make_shared<LoxFunction>(std::any_cast<LoxFunction>(callee));

    if (arguments.size() != function->arity()) {
      throw new RuntimeException(expr->paren, "Expected " +
          std::to_string(function->arity()) + " arguments but got " +
          std::to_string(arguments.size()) + ".");
    }
    
    return function->call(*this, arguments);

}

std::any Interpreter::visitReturnStmt(const ReturnStmt* stmt) {
    std::any value;
    if(stmt->value.has_value()){
        value = evaluate(stmt->value.value());
    }

    throw Return(value);
}

std::any Interpreter::visitUnaryExpr(const UnaryExpr* expr) {
    std::any right = evaluate(expr->right);

    switch (expr->op.type) {
      case BANG:
        return   std::make_any<bool>(!isTruthy(right));
      case MINUS:
        checkNumberOperand(expr->op, right);
        return std::make_any<bool>(-(stod(std::any_cast<std::string>(right))));
      default:
        return std::make_any<std::string>("");
    }
}


std::any Interpreter::visitGroupingExpr(const GroupingExpr* expr) {
    return evaluate(expr->expression);
}


std::any Interpreter::visitLiteralExpr(const LiteralExpr* expr) {
    if(expr->value.type == STRING || expr->value.type == NUMBER){
      return expr->value.literal;
    }
    return expr->value;
}

std::any Interpreter::visitVariableExpr(const VariableExpr* expr) {
    return lookUpVariable(expr->name, expr);
}

void Interpreter::interpret(std::vector<std::shared_ptr<Stmt>> statements) {
  try {
    for (std::shared_ptr<Stmt> statement : statements) {
      execute(statement);
    }
  } catch (RuntimeException error) {
    Lox lox;
    lox.runtimeError(error);
  }
}


//  void Interpreter::interpret(std::shared_ptr<Expr> expression) { 
//     try {
//       std::any value = evaluate(expression);
//       if (value.type() == typeid(std::string)){
//         std::cout << std::any_cast<std::string>(value) << std::endl;
//       } else if (value.type() == typeid(bool)){
//         std::cout << std::to_string(std::any_cast<bool>(value))  << std::endl;
//       } else if (value.type() == typeid(double)){
//         std::cout << std::to_string(std::any_cast<double>(value))  << std::endl;
//       } else {
//          std::cout << "unknown";
//       }

//     } catch (RuntimeException error) {
//       Lox lox;
//       lox.runtimeError(error);
//     }
//   }

