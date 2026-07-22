#include "logbook.h"

namespace logbook {

Logbook::Logbook(const std::string& filename, implvl ilvl) noexcept
    : file_(filename, std::ios_base::app), ilvl_(ilvl){};

void Logbook::set_ilvl(implvl ilvl) noexcept { ilvl_ = ilvl; }

Logbook::State Logbook::write(const std::string& msg, implvl ilvl) noexcept {
  // filtered case
  if (ilvl > ilvl_) return State::Filtered;

  // try block for any of string ops
  try {
    std::string_view lvl = ilvl.to_string();
    std::string time = gettime();

    // appends and reserve for avoid multiple allocation, may help
    std::string line;
    line.reserve(lvl.size() + time.size() + msg.size() + 3);
    line.append(lvl).append(1, ' ');
    line.append(time).append(1, ' ');
    line.append(msg).append(1, '\n');

    // open check, may be earler
    if (!file_.is_open()) return State::Err;

    file_ << line << std::flush;

    // badbit check
    if (!file_) return State::Err;

    return State::OK;
  } catch (...) {
    return State::Err;
  }
}

}  // namespace logbook