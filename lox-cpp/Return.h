#ifndef RETURN_H
#define RETURN_H
#include <exception>
#include <any>

class Return : std::exception {
  public:
  const std::any value;
  Return(std::any value):
  value(value){}

};

#endif