#include <chrono>
#include <cstdio>
#include <functional>
#include <future>

#include "chassis/connection.hh"

struct Controller {
  Connection connection;
  std::chrono::milliseconds interval;
  bool running = false;

  Controller(const char *path) : connection(path) {
    running = true;
    std::thread([this]() {
      while (running) {
        connection.run();
        std::this_thread::sleep_for(interval);
      }
    }).detach();
  }

  ~Controller() { running = false; }
};