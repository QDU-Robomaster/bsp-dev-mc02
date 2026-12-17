#pragma once

#include <cstdint>

// Lower-board Debug only. EmberProbe reads these scalars directly from RAM.
extern "C"
{
inline volatile float dbg_target_yaw_rad = 0.0f;
inline volatile float dbg_imu_yaw_rad = 0.0f;
inline volatile float dbg_yaw_error_rad = 0.0f;
inline volatile float dbg_yaw_motor_pos_rad = 0.0f;
inline volatile float dbg_yaw_z1_rad_s = 0.0f;
inline volatile float dbg_yaw_z2_rad_s2 = 0.0f;
inline volatile float dbg_yaw_a_prev_rad_s2 = 0.0f;
inline volatile float dbg_yaw_wy_rad_s = 0.0f;
inline volatile float dbg_yaw_wo_rad_s = 0.0f;
inline volatile float dbg_yaw_dt_s = 0.0f;
inline volatile float dbg_yaw_eso_gain = 0.0f;
inline volatile float dbg_yaw_eso_comp = 0.0f;    // rad/s², subtracted from command
inline volatile float dbg_yaw_eso_torque = 0.0f;  // N·m before total torque saturation
inline volatile uint32_t dbg_yaw_eso_valid = 0U;
inline volatile float dbg_chassis_vw = 0.0f;  // rad/s before the motion threshold
inline volatile uint32_t dbg_chassis_is_moving = 0U;
inline volatile uint32_t dbg_chassis_active = 0U;
inline volatile float dbg_chassis_drive_0_target_rad_s = 0.0f;
inline volatile float dbg_chassis_drive_1_target_rad_s = 0.0f;
inline volatile float dbg_chassis_drive_2_target_rad_s = 0.0f;
inline volatile float dbg_chassis_drive_3_target_rad_s = 0.0f;
}

namespace ChassisDebug
{
inline void CaptureYawAngles(float target, float imu, float error, float motor_pos)
{
  dbg_target_yaw_rad = target;
  dbg_imu_yaw_rad = imu;
  dbg_yaw_error_rad = error;
  dbg_yaw_motor_pos_rad = motor_pos;
}

inline void CaptureYawEso(float z1, float z2, float a_prev, float wy, float wo, float dt)
{
  dbg_yaw_z1_rad_s = z1;
  dbg_yaw_z2_rad_s2 = z2;
  dbg_yaw_a_prev_rad_s2 = a_prev;
  dbg_yaw_wy_rad_s = wy;
  dbg_yaw_wo_rad_s = wo;
  dbg_yaw_dt_s = dt;
}

inline void CaptureYawComp(float gain, float comp, float torque)
{
  dbg_yaw_eso_gain = gain;
  dbg_yaw_eso_comp = comp;
  dbg_yaw_eso_torque = torque;
  dbg_yaw_eso_valid = 1U;
}

inline void InvalidateYawEso() { dbg_yaw_eso_valid = 0U; }

inline void CaptureDrive(bool active, bool moving, float vw, const float (&targets)[4])
{
  dbg_chassis_vw = vw;
  dbg_chassis_is_moving = moving;
  dbg_chassis_drive_0_target_rad_s = targets[0];
  dbg_chassis_drive_1_target_rad_s = targets[1];
  dbg_chassis_drive_2_target_rad_s = targets[2];
  dbg_chassis_drive_3_target_rad_s = targets[3];
  dbg_chassis_active = active;
}
}  // namespace ChassisDebug
