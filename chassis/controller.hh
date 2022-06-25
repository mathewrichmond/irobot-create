#include <chrono>
#include <cstdio>
#include <functional>
#include <future>

#include "chassis/connection.hh"

enum Control { Listen, Clean };

namespace chassis {
namespace controller {

using namespace chassis::connection;

struct Controller {
  Connection connection;
  std::chrono::milliseconds interval;
  bool running = false;

  void listen(const unsigned long &steps) {
    for (unsigned long i = 0; i < steps; ++i) {
      connection.read_sensor_data();
      std::cout << connection.mode() << std::endl;
      std::this_thread::sleep_for(interval);
    }
  }

  void clean(const unsigned long &steps) {
    connection.clean();
    for (unsigned long i = 0; i < steps; ++i) {
      std::this_thread::sleep_for(interval);
    }
  }

  void run(const Control &control, const unsigned long &steps) {
    if (running) {
      return;
    }
    running = true;
    switch (control) {
    case Listen:
      listen(steps);
      break;
    case Clean:
      clean(steps);
      break;
    }
    running = false;
  }

  void launch(const Control &control, const unsigned long &steps) {
    std::future<void> future = std::async(
        std::launch::async, std::bind(&Controller::run, this, control, steps));
  }

  Controller(const char *path) : connection(path) {}

  ~Controller() { running = false; }
};

} // namespace controller
} // namespace chassis
