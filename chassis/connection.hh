#include "chassis/messages.hh"
#include "chassis/serial.hh"

namespace chassis {
namespace connection {

using namespace chassis::messages;
using namespace chassis::serial;

struct Connection : Serial {
  short velocity;
  short radius;
  SensorData sensor_data;

  const Mode &mode() const { return sensor_data.mode; }

  void read_sensor_data() {
    transmit(OpcodeQuery);
    receive(sensor_data);
  }
  void drive() {
    DriveCommand drive_command;
    drive_command.radius = radius;
    drive_command.velocity = velocity;
    transmit(drive_command);
  }
  void reset() { transmit(OpcodeReset); }
  void seek_dock() { transmit(OpcodeSeekDock); }
  void clean() { transmit(OpcodeClean); }

  Connection(const char *path) : Serial(path) {
    // Start the controller connection.
    transmit(OpcodeStart);
  }

  ~Connection() {
    // Reset the controller to off mode.
    transmit(OpcodeStop);
  }
};

} // namespace connection
} // namespace chassis
