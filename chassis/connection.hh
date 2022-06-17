#include "chassis/messages.hh"
#include "chassis/serial.hh"

enum Control { ControlClean, ControlDrive, ControlReset, ControlSeekDock };

struct Connection : Serial {
  Control control;
  short velocity;
  short radius;
  SensorData sensor_data;

  Connection(const char *path) : Serial(path) {
    // Start the controller connection.
    transmit(OpcodeStart);
  }

  void run() {
    DriveCommand drive_command;
    switch (control) {
    case ControlClean:
      transmit(OpcodeClean);
      break;
    case ControlDrive:
      drive_command.radius = radius;
      drive_command.velocity = velocity;
      transmit(drive_command);
      break;
    case ControlReset:
      transmit(OpcodeReset);
      break;
    case ControlSeekDock:
      transmit(OpcodeSeekDock);
      break;
    }
    transmit(OpcodeQuery);
    receive(sensor_data);
  }

  ~Connection() {
    // Reset the controller to off mode.
    transmit(OpcodeStop);
  }
};