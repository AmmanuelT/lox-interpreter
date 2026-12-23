#ifndef NATIVE_CALLABLE_H
#define NATIVE_CALLABLE_H
#include "Ast.h"
#include "Environment.h"
#include "LoxCallable.h"
#include "Interpreter.h"
#include <memory>
#include <string>
#include "Return.h"

class Interpreter;

class NativeTime : LoxCallable {
    public:
      int arity() override { return 0; }
      int type() override { return 0; }
      std::any call(Interpreter interpreter, std::vector<std::any> arguments)  override {
        std::int64_t millis = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        std::any res = std::any_cast<long long>(millis);
        return res;
      }
      
};


#endif