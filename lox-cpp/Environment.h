#ifndef ENVIONMENT_H
#define ENVIONMENT_H
#include "Token.h"
#include <map>
#include<any>
#include <memory>

class Environment {
    std::map<std::string, std::any> values;
    std::shared_ptr<Environment> enclosing;
    Environment ancestor(int distance);
    public:
    Environment(){}
    Environment(std::shared_ptr<Environment> enclosing):
    enclosing(enclosing)
    {}
    void define(std::string name,std::any value);
    std::any get(Token name) const;
    void assign(Token name, std::any value);
    std::any getAT(int distance, std::string name);
};
#endif