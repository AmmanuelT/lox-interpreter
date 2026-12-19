#ifndef CALLABLE_H
#define CALLABLE_H
#include <any>


class Interpreter;
class LoxCallable{
    public:
        virtual int arity() = 0;
        virtual int type() = 0;
        virtual std::any call(Interpreter interpreter, std::vector<std::any> arguments) = 0;
};


#endif
