/**
 * References:
 *
 * https://www.irobotweb.com/-/media/MainSite/Files/About/STEM/Create/2018-07-19_iRobot_Roomba_600_Open_Interface_Spec.pdf
 *
 */

namespace chassis {
namespace messages {

enum Opcode : unsigned char {
  OpcodeReset = 7,
  OpcodeStart = 128,
  OpcodeSafe = 131,
  OpcodeFull = 132,
  OpcodePower = 133,
  OpcodeClean = 135,
  OpcodeDrive = 137,
  OpcodeQuery = 142,
  OpcodeSeekDock = 143,
  OpcodeStop = 173,
};

enum Mode : unsigned char {
  ModeOff = 0,
  ModePassive = 1,
  ModeSafe = 2,
  ModeFull = 3,
};

struct DriveCommand {
  Opcode opcode = OpcodeDrive;
  short velocity = 0;
  short radius = 0;
};

struct QueryCommand {
  Opcode opcode = OpcodeQuery;
  unsigned char packet = 6;
};

struct SensorData {
  unsigned char bumps_wheel_drops;
  unsigned char wall;
  unsigned char cliff_left;
  unsigned char cliff_front_left;
  unsigned char cliff_front_right;
  unsigned char cliff_right;
  unsigned char virtual_wall;
  unsigned char over_currents;
  unsigned char dirt_detect;
  unsigned char unused_1;
  unsigned char ir_opcode;
  unsigned char buttons;
  short distance;
  short angle;
  unsigned char charging_state;
  unsigned short voltage;
  short current;
  char temperature;
  unsigned short battery_charge;
  unsigned short battery_capacity;
  unsigned short wall_signal;
  unsigned short cliff_left_signal;
  unsigned short cliff_front_left_signal;
  unsigned short cliff_front_right_signal;
  unsigned short cliff_right_signal;
  unsigned char unused_2;
  unsigned short unused_3;
  unsigned short charger_available;
  Mode mode;
  unsigned short song_number;
  unsigned short song_playing;
  unsigned short io_stream_num_packets;
  short velocity;
  short radius;
  short velocity_right;
  short velocity_left;
  short encoder_counts_left;
  short encoder_counts_right;
  unsigned char light_bumper;
  unsigned short light_bump_left_signal;
  unsigned short light_bump_front_left_signal;
  unsigned short light_bump_center_left_signal;
  unsigned short light_bump_center_right_signal;
  unsigned short light_bump_front_right_signal;
  unsigned short light_bump_right_signal;
  unsigned char ir_opcode_left;
  unsigned char ir_opcode_right;
  short left_motor_current;
  short right_motor_current;
  short main_brush_current;
  short side_brush_current;
  unsigned char stasis;
};

} // namespace messages
} // namespace chassis
