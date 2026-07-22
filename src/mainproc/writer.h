/*
 *   This header provides LogEnty struct, not for purpose, it just happens
 */

#ifndef WRITER_H
#define WRITER_H

#include <iostream>
#include <string>

#include "logbook.h"
#include "simpleQ.h"

using namespace logbook;

struct LogEntry {
  std::string msg;
  logbook::LevelWrapper lvlw;
};

#endif