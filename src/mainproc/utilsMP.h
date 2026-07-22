/*
 *   This header provides input parsing functionality
 */

#ifndef UTILSMP_H
#define UTILSMP_H

#include <iostream>
#include <optional>

#include "ilvl.h"

// Config end LogEntry are aliases(
struct Config {
  std::string filename;
  logbook::LevelWrapper lvlw = logbook::LevelWrapper::il::MID;
};

std::optional<Config> parse_args(int argc, char** argv) noexcept;

#endif