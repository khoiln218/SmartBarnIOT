#pragma once
#include <stdint.h>

// Thuật toán điều khiển, không phụ thuộc phần cứng.
namespace control {

enum class TempState : uint8_t { Cold, Cool, Optimal, Warm, Hot, Unknown };
enum class Mode : uint8_t { Auto, Manual };
enum class Device : uint8_t { Heater, Fan };

// Công suất tính theo phần trăm: 0, 50 hoặc 100
struct Output {
  uint8_t heater;
  uint8_t fan;
};

struct Settings {
  float tempHysteresis;
  int gasOn;
  int gasOff;
  uint32_t manualOfflineTimeoutMs;
};

struct Inputs {
  bool tempValid;
  float temperature;
  bool gasValid;
  int gas;
};

TempState classify(float temperature);
Output outputFor(TempState state);

class Controller {
 public:
  explicit Controller(const Settings& settings);

  Output update(const Inputs& inputs);

  // Chuyển sang thủ công thì giữ nguyên trạng thái đang chạy
  void setMode(Mode mode);

  // Công tắc cấp 1 (50) và cấp 2 (100). Bị bỏ qua ở chế độ tự động.
  void setSwitch(Device device, uint8_t level, bool on);

  // Trả về true nếu vừa tự chuyển về tự động do mất kết nối quá lâu
  bool checkOffline(uint32_t nowMs, bool offline);

  Mode mode() const { return mode_; }
  Output output() const { return output_; }
  TempState tempState() const { return tempState_; }
  bool polluted() const { return polluted_; }

 private:
  void updateTempState(const Inputs& inputs);
  void updatePollution(const Inputs& inputs);
  Output autoOutput() const;

  Settings settings_;
  Mode mode_ = Mode::Auto;
  Output output_ = {0, 0};
  Output manual_ = {0, 0};
  TempState tempState_ = TempState::Unknown;
  bool polluted_ = false;
  bool offlineTiming_ = false;
  uint32_t offlineSinceMs_ = 0;
};

}  // namespace control
