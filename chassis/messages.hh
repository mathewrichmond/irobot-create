/**
 * References:
 *
 * https://www.irobotweb.com/-/media/MainSite/Files/About/STEM/Create/2018-07-19_iRobot_Roomba_600_Open_Interface_Spec.pdf
 *
 */

namespace chassis {
namespace messages {

enum Opcode : uint8_t {
  OpcodeReset = 7,
  OpcodeStart = 128,
  OpcodeSafe = 131,
  OpcodeFull = 132,
  OpcodePower = 133,
  OpcodeClean = 135,
  OpcodeDrive = 137,
  OpcodeSensors = 142,
  OpcodeStream = 148,
  OpcodeQueryList = 149,
  OpcodeStopStream = 150,
  OpcodeSeekDock = 143,
  OpcodeStop = 173,
};

enum Mode : uint8_t {
  ModeOff = 0,
  ModePassive = 1,
  ModeSafe = 2,
  ModeFull = 3,
};

enum ChargingState : uint8_t {
  NotCharging = 0,
  ReconditioningCharging = 1,
  FullCharging = 2,
  TrickleCharging = 3,
  Waiting = 4,
  ChargingFaultCondition = 5,
};

struct DriveCommand {
  Opcode opcode = OpcodeDrive;
  uint16_t velocity = 0;
  uint16_t radius = 0;
};

struct SensorsCommand {
  Opcode opcode = OpcodeSensors;
  uint8_t packet;
};

struct QueryList {
  Opcode opcode = OpcodeQueryList;
  uint8_t packet_count = 4;
  uint8_t voltage = 22;
  uint8_t current = 23;
  uint8_t temperature = 24;
  uint8_t io_mode = 35;
};

struct BumpsAndWheelDrops {
  bool right_bump : 1;
  bool left_bump : 1;
  bool right_wheel_drop : 1;
  bool left_wheel_drop : 1;
};

struct QueryData {
  uint16_t voltage;
  int16_t current;
  int8_t temperature;
  uint8_t io_mode;
};

struct SensorData {
  uint8_t bumps_wheel_drops;
  uint8_t wall;
  uint8_t cliff_left;
  uint8_t cliff_front_left;
  uint8_t cliff_front_right;
  uint8_t cliff_right;
  uint8_t virtual_wall;
  uint8_t over_currents;
  uint8_t dirt_detect;
  uint8_t unused_1;
  uint8_t ir_opcode;
  uint8_t buttons;
  int16_t distance;
  int16_t angle;
  uint8_t charging_state;
  uint16_t voltage;
  int16_t current;
  uint8_t temperature;
  uint16_t battery_charge;
  uint16_t battery_capacity;
  uint16_t wall_signal;
  uint16_t cliff_left_signal;
  uint16_t cliff_front_left_signal;
  uint16_t cliff_front_right_signal;
  uint16_t cliff_right_signal;
  uint8_t unused_2;
  uint16_t unused_3;
  uint16_t charger_available;
  Mode mode;
  uint16_t song_number;
  uint16_t song_playing;
  uint16_t io_stream_num_packets;
  int16_t velocity;
  int16_t radius;
  int16_t velocity_right;
  int16_t velocity_left;
  int16_t encoder_counts_left;
  int16_t encoder_counts_right;
  uint8_t light_bumper;
  uint16_t light_bump_left_signal;
  uint16_t light_bump_front_left_signal;
  uint16_t light_bump_center_left_signal;
  uint16_t light_bump_center_right_signal;
  uint16_t light_bump_front_right_signal;
  uint16_t light_bump_right_signal;
  uint8_t ir_opcode_left;
  uint8_t ir_opcode_right;
  int16_t left_motor_current;
  int16_t right_motor_current;
  int16_t main_brush_current;
  int16_t side_brush_current;
  uint8_t stasis;
};

} // namespace messages
} // namespace chassis
