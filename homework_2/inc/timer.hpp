#include <chrono>
namespace custom {
class Timer {
public:
  void start();
  void stop();
  double elapsed_ms() const;
  void reset();

private:
  std::chrono::time_point<std::chrono::high_resolution_clock> start_time;
  std::chrono::time_point<std::chrono::high_resolution_clock> end_time;
  bool m_isRunning;
};
} // namespace custom