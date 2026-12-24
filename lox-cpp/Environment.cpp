#include "Environment.h"
#include "Interpreter.h"

void Environment::define(std::string name, std::any value) {
    values.insert({name, value});
}

void Environment::assign(Token name, std::any value){
    if (values.find(name.lexeme) != values.end()) {
        values[name.lexeme] = value;
        return;
    }
    if (enclosing != nullptr) enclosing->assign(name, value);return;
    throw new RuntimeException(name,"Undefined variable '" + name.lexeme + "'.");
}

std::any Environment::get(Token name) const{
    if (values.find(name.lexeme) != values.end()) {
        return values.find(name.lexeme)->second;
    }
    if (enclosing != nullptr) return enclosing->get(name);
    throw new RuntimeException(name,"Undefined variable '" + name.lexeme + "'.");
}

std::any Environment::getAT(int distance, std::string name){
    return ancestor(distance).values[name];
}

Environment Environment::ancestor(int distance) {
    Environment environment = *this;
    for (int i = 0; i < distance; i++) {
        environment = environment.enclosing; 
    }
    return environment;
}