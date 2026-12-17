#pragma once

#include <cmath>

#include "HelmProtocol.hpp"
#include "thread.hpp"
#include "topic.hpp"
#include "transform.hpp"

extern "C"
{
inline volatile float dbg_gyro_x_rad_s = 0.0f;
inline volatile float dbg_gyro_y_rad_s = 0.0f;
inline volatile float dbg_gyro_z_rad_s = 0.0f;
inline volatile float dbg_accel_x_g = 0.0f;
inline volatile float dbg_accel_y_g = 0.0f;
inline volatile float dbg_accel_z_g = 0.0f;
inline volatile float dbg_imu_roll_rad = 0.0f;
inline volatile float dbg_imu_pitch_rad = 0.0f;
inline volatile float dbg_imu_yaw_rad = 0.0f;
inline volatile float dbg_target_yaw_rad = 0.0f;
inline volatile float dbg_yaw_motor_pos_rad = 0.0f;
inline volatile uint32_t dbg_yaw_motor_valid = 0U;
}

namespace GimbalDebug
{
inline void Sample(void*)
{
  using Vector3 = Eigen::Matrix<float, 3, 1>;
  LibXR::Topic::ASyncSubscriber<Vector3> gyro("gimbal_gyro");
  LibXR::Topic::ASyncSubscriber<Vector3> accel("gimbal_accl");
  LibXR::Topic::ASyncSubscriber<LibXR::EulerAngle<float>> euler("gimbal_euler");
  LibXR::Topic::ASyncSubscriber<HelmInfantry::HelmBaseStatus> base("helm_base_status");
  LibXR::Topic::ASyncSubscriber<HelmInfantry::HelmCtrlSync> sync("helm_ctrl_sync");
  sync.StartWaiting();
  gyro.StartWaiting();
  accel.StartWaiting();
  euler.StartWaiting();
  base.StartWaiting();

  uint8_t last_boot_id = 0U;
  uint16_t last_status_seq = 0U;
  uint32_t last_base_ms = 0U;
  bool yaw_online = false;
  auto wake = LibXR::Timebase::GetMilliseconds();
  for (;;)
  {
    const uint32_t now_ms = LibXR::Thread::GetTime();
    if (gyro.Available())
    {
      const auto& value = gyro.GetData();
      dbg_gyro_x_rad_s = value.x();
      dbg_gyro_y_rad_s = value.y();
      dbg_gyro_z_rad_s = value.z();
      gyro.StartWaiting();
    }
    if (accel.Available())
    {
      const auto& value = accel.GetData();
      dbg_accel_x_g = value.x();
      dbg_accel_y_g = value.y();
      dbg_accel_z_g = value.z();
      accel.StartWaiting();
    }
    if (euler.Available())
    {
      const auto& value = euler.GetData();
      dbg_imu_roll_rad = value.Roll();
      dbg_imu_pitch_rad = value.Pitch();
      dbg_imu_yaw_rad = value.Yaw();
      euler.StartWaiting();
    }
    if (sync.Available())
    {
      dbg_target_yaw_rad = sync.GetData().target_yaw_rad;
      sync.StartWaiting();
    }
    if (base.Available())
    {
      const auto value = base.GetData();
      base.StartWaiting();
      if (value.proto_ver == HelmInfantry::PROTO_VERSION && value.base_boot_id != 0U &&
          (value.base_boot_id != last_boot_id || value.status_seq != last_status_seq))
      {
        last_boot_id = value.base_boot_id;
        last_status_seq = value.status_seq;
        last_base_ms = now_ms;
        yaw_online = (value.flags & HelmInfantry::HelmBaseStatus::FLAG_YAW_ONLINE) != 0U &&
                     std::isfinite(value.yaw_motor_pos_rad);
        if (yaw_online)
        {
          dbg_yaw_motor_pos_rad = value.yaw_motor_pos_rad;
        }
      }
    }
    // Match the upper-board base status timeout in helm_gimbal.yaml.
    dbg_yaw_motor_valid = yaw_online && (now_ms - last_base_ms <= 50U);
    LibXR::Thread::SleepUntil(wake, 5U);
  }
}

inline void Start()
{
  static LibXR::Thread thread;
  thread.Create(static_cast<void*>(nullptr), &Sample, "gimbal_debug", 1024,
                LibXR::Thread::Priority::LOW);
}
}  // namespace GimbalDebug
