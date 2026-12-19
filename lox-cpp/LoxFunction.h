#ifndef LOXFUNCTION_H
#define LOXFUNCTION_H
#include "Ast.h"
#include "Environment.h"
#include "LoxCallable.h"
#include "Interpreter.h"
#include <memory>
#include "Return.h"

class LoxFunction : LoxCallable {
    FunctionStmt declaration;
    const std::shared_ptr<Environment> closure;
    public:
      LoxFunction(FunctionStmt declaration, std::shared_ptr<Environment> closure):
      declaration(declaration),closure(closure){}
      int arity() override { return declaration.params.size(); }
      int type() override { return 0; }

      std::any call(Interpreter interpreter, std::vector<std::any> arguments)  override {
        std::shared_ptr<Environment> globals = std::make_shared<Environment>(interpreter.globals);
        std::shared_ptr<Environment> environment = std::make_shared<Environment>(closure);

        for (int i = 0; i < declaration.params.size(); i++) {
            environment->define(declaration.params[i].lexeme,
            arguments[i]);
        }
        std::any resp;
        std::shared_ptr<Environment> previous = interpreter.environment;
        try{
            interpreter.executeBlock(declaration.body, environment);
        } catch (Return r){
            resp = r.value;
        }
        interpreter.environment = previous;
        return resp;
      }

      std::string toString() {
          return "<fn " + declaration.name.lexeme + ">";
      }
};

#endif