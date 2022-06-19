#include <chrono>
#include <thread>

#include "chassis/controller.hh"

int main() {
  Controller control("/dev/ttyUSB0");
  control.connection.control = ControlDrive;
  control.connection.radius = 0;
  control.connection.velocity = 100;
  std::this_thread::sleep_for(std::chrono::milliseconds(5000));
  control.connection.radius = 0;
  control.connection.velocity = -100;
  std::this_thread::sleep_for(std::chrono::milliseconds(5000));
  control.connection.radius = 0;
  control.connection.velocity = 0;
  std::this_thread::sleep_for(std::chrono::milliseconds(5000));
}