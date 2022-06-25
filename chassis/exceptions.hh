#include <exception>
#include <iostream>

struct SetupFailed : public std::exception {
  virtual const char *what() const throw() { return "Setup failed."; }
};