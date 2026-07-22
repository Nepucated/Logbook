#include "ilvl.h"

namespace logbook {
// made it conservatively, just il::MID for completeness
LevelWrapper::LevelWrapper() noexcept : ilvl_(il::MID) {}
LevelWrapper::LevelWrapper(il ilvl) noexcept : ilvl_(ilvl) {}
LevelWrapper::LevelWrapper(int ilvl) noexcept {
  auto opt = int_to_implvl(ilvl);
  opt ? ilvl_ = opt.value() : ilvl_ = il::MID;
}
LevelWrapper::LevelWrapper(const std::string& ilvl) noexcept {
  auto opt = from_string(ilvl);
  opt ? ilvl_ = opt.value() : ilvl_ = il::MID;
}

LevelWrapper::opt_il LevelWrapper::from_string(
    const std::string& str) noexcept {
  if (str == "HIGH") return il::HIGH;
  if (str == "MID") return il::MID;
  if (str == "LOW") return il::LOW;
  return std::nullopt;
}

LevelWrapper::opt_il LevelWrapper::int_to_implvl(int val) noexcept {
  if (val < static_cast<int>(il::HIGH) || val > static_cast<int>(il::LOW)) {
    return std::nullopt;
  }
  return static_cast<il>(val);
}

std::string_view LevelWrapper::to_string() const noexcept {
  switch (ilvl_) {
    case il::HIGH:
      return "[HIGH]";
    case il::MID:
      return "[MID]";
    case il::LOW:
      return "[LOW]";
  }
  return {};
}

bool LevelWrapper::operator<(lw other) noexcept { return ilvl_ < other.ilvl_; }

bool LevelWrapper::operator>(lw other) noexcept { return ilvl_ > other.ilvl_; }

bool LevelWrapper::operator==(lw other) noexcept {
  return ilvl_ == other.ilvl_;
}
}  // namespace logbook
