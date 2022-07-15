#include "chassis/messages.hh"
#include "chassis/serial.hh"

namespace chassis {
namespace connection {

using namespace chassis::messages;
using namespace chassis::serial;

struct Connection : Serial {
  short velocity;
  short radius;
  QueryData data;

  void clean() { transmit(OpcodeClean); }
  void drive() {
    std::cout << "Sending drive." << std::endl;
    DriveCommand drive_command;
    drive_command.radius = radius;
    drive_command.velocity = velocity;
    transmit(drive_command);
  }
  void query() {
    std::cout << "Querying sensor data." << std::endl;
    flush();
    transmit(QueryList());
    receive(data);
  }
  void reset() {
    std::cout << "Sending reset." << std::endl;
    transmit(OpcodeReset);
  }
  void safe() {
    std::cout << "Sending safe." << std::endl;
    transmit(OpcodeSafe);
  }
  void seek_dock() {
    std::cout << "Sending seek dock." << std::endl;
    transmit(OpcodeSeekDock);
  }
  void sensors(uint8_t packet = 6) {
    std::cout << "Querying packet group " << (int)packet << std::endl;
    SensorsCommand sensors_command;
    sensors_command.packet = packet;
    transmit(sensors_command);
  }
  void start() {
    std::cout << "Sending start." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    transmit(OpcodeStart);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
  void stop() {
    std::cout << "Sending stop." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    transmit(OpcodeStop);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }

  Connection(const char *path) : Serial(path) { start(); }

  ~Connection() { stop(); }
};

} // namespace connection
} // namespace chassis
