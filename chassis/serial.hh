// C library headers.
#include <string.h>

// Linux headers.
#include <fcntl.h>   // Contains file controls like O_RDWR.
#include <termios.h> // Contains POSIX terminal control definitions.
#include <unistd.h>  // write(), read(), close().

#include "chassis/exceptions.hh"

namespace chassis {
namespace serial {

using namespace chassis::exceptions;

struct Serial {
  int serial_port;
  struct termios tty;

  Serial(const char *path) {
    serial_port = open(path, O_RDWR);
    if (serial_port < 0) {
      fprintf(stderr, "Error: opening serial port failed.");
      fprintf(stderr, "path %s:\n", path);
      throw SetupFailed();
    }
    if (tcgetattr(serial_port, &tty) != 0) {
      fprintf(stderr, "Error: reading serial port configuration failed.");
      fprintf(stderr, "serial_port %d:\n", serial_port);
      throw SetupFailed();
    }

    // Set in/out baud rate to be 115200.
    cfsetispeed(&tty, B115200);
    cfsetospeed(&tty, B115200);

    // Save tty settings, also checking for error.
    if (tcsetattr(serial_port, TCSANOW, &tty) != 0) {
      fprintf(stderr, "Error: setting baud rate failed.");
      fprintf(stderr, "serial_port %x:\n", TCSANOW);
      throw SetupFailed();
    }
  }

  ~Serial() {
    // Close the serial port.
    close(serial_port);
  }

  template <typename Data> void receive(const Data &data) {
    const size_t &data_size = sizeof(data);
    void *data_ptr = (void *)&data;
    if (read(serial_port, data_ptr, data_size) != data_size) {
      fprintf(stderr, "Error: read failed.");
      throw ReadFailed();
    }
  }

  template <typename Command> void transmit(const Command &command) {
    const size_t &command_size = sizeof(command);
    if (write(serial_port, &command, command_size) != command_size) {
      fprintf(stderr, "Error: write.");
      throw WriteFailed();
    }
  }
};

} // namespace serial
} // namespace chassis
