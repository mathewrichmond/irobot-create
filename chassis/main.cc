#include <chrono>
#include <iostream>
#include <thread>

#include "chassis/connection.hh"

using namespace chassis::connection;

int main() {
  Connection connection("/dev/ttyUSB0");

  connection.query();
  std::cout << "io mode " << (int)connection.data.io_mode << std::endl;
  std::cout << "voltage " << (int)connection.data.voltage << std::endl;
  std::cout << "current " << (int)connection.data.current << std::endl;
  std::cout << "temperature " << (int)connection.data.temperature << std::endl;
}