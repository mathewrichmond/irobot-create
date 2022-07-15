// C library headers.
#include <iostream>
#include <string.h>

// Linux headers.
#include <fcntl.h> // Contains file controls like O_RDWR.
#include <sys/ioctl.h>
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
      std::cerr << "Serial port open failed. path: " << path << std::endl;
      throw SetupFailed();
    }
    if (tcgetattr(serial_port, &tty) != 0) {
      std::cerr << "Reading serial port configuration failed. serial_port: "
                << serial_port << std::endl;
      throw SetupFailed();
    }

    // Set in/out baud rate to be 115200.
    cfsetispeed(&tty, B115200);
    cfsetospeed(&tty, B115200);

    // Set character size.
    tty.c_cflag &= ~CSIZE; // Mask the character size bits
    tty.c_cflag |= CS8;    // Select 8 data bits

    // Set raw mode.
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_oflag &= ~OPOST;

    // Save tty settings, also checking for error.
    if (tcsetattr(serial_port, TCSANOW, &tty) != 0) {
      std::cerr << "Setting baud rate failed." << std::endl;
      throw SetupFailed();
    }
  }

  ~Serial() {
    // Close the serial port.
    close(serial_port);
  }

  void flush(uint8_t dir = 0) { ioctl(serial_port, TCFLSH, dir); }

  template <typename Data> void receive(const Data &data) {
    const size_t &data_size = sizeof(data);
    void *data_ptr = (void *)&data;
    int bytes_read = read(serial_port, data_ptr, data_size);
    if (bytes_read < 0) {
      std::cout << "Read error " << bytes_read << std::endl;
      throw ReadFailed();
    } else if (bytes_read != data_size) {
      std::cout << "Received " << bytes_read << " expected " << data_size
                << std::endl;
      throw ReadFailed();
    }
  }

  template <typename Command> void transmit(const Command &command) {
    const size_t &command_size = sizeof(command);
    while (true) {
      const int &write_result = write(serial_port, &command, command_size);
      if (write_result == command_size) {
        break;
      } else if (write_result < 0) {
        std::cerr << "Write failed." << std::endl;
        throw WriteFailed();
      } else {
        std::cerr << "Write incomplete." << std::endl;
        throw WriteFailed();
      }
    }
  }
};

} // namespace serial
} // namespace chassis
