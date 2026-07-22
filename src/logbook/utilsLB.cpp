#include "utilsLB.h"

namespace logbook {

std::string gettime() {
  // c++ chrono and c-style tm, std::format and other since c++20
  auto now = std::chrono::system_clock::now();
  std::time_t t = std::chrono::system_clock::to_time_t(now);
  std::tm tm{};
  localtime_r(&t, &tm);

  // stringstream may help with multiple allocation on calls
  std::ostringstream oss;
  // pseudo exception safety for oss.operator<< and std::put_time
  try {
    oss << std::put_time(&tm, "[%F %T]");
    return oss.str();
  } catch (...) {
    return "[NULL]";
  }
}

}  // namespace logbook