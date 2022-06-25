#include <chrono>
#include <iostream>
#include <thread>

#include "chassis/controller.hh"

using namespace chassis::controller;

int main() {
  Controller control("/dev/ttyACM0");
  control.launch(Control::Listen, 100);
  // std::this_thread::sleep_for(std::chrono::milliseconds(5000));
}