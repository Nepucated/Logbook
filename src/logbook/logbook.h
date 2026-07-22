/*
 *   This header provides logging in file functionality
 */

#ifndef LOGBOOK_H
#define LOGBOOK_H

#include <fstream>
#include <string>

#include "ilvl.h"
#include "utilsLB.h"

namespace logbook {

class Logbook {
 public:
  using implvl = LevelWrapper;

  // enum for simple return codes
  enum class State { OK, Filtered, Err };

 private:
  std::ofstream file_;
  implvl ilvl_;

 public:
  // needed consturctors, move by default, copy deleted for fstream purpose
  Logbook(const std::string& filename, implvl ilvl = implvl::il::MID) noexcept;
  Logbook(Logbook& other) = delete;

  // level setter / getter not required
  void set_ilvl(implvl ilvl) noexcept;

  // writing in file function
  State write(const std::string& msg, implvl ilvl) noexcept;
};

}  // namespace logbook

#endif