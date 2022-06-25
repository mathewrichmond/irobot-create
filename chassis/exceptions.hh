#include <exception>
#include <iostream>

namespace chassis {
namespace exceptions {

struct SetupFailed : public std::exception {
  virtual const char *what() const throw() { return "Serial setup failed."; }
};

struct ReadFailed : public std::exception {
  virtual const char *what() const throw() { return "Serial read failed."; }
};

struct WriteFailed : public std::exception {
  virtual const char *what() const throw() { return "Serial write failed."; }
};

} // namespace exceptions
} // namespace chassis
