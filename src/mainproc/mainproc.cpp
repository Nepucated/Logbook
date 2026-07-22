/*
 *   This surce file provides main logic and user input processing
 */

#include <atomic>
#include <csignal>
#include <iostream>
#include <thread>

#include "utilsMP.h"
#include "writer.h"

volatile std::sig_atomic_t flag = 1;

// signal handler for crtl+C
void signal_handler(int) { flag = 0; }

// thread function
void writer_func(SimpleQ<LogEntry>& q, Logbook& lb) {
  LogEntry le;
  try {
    while (q.try_pop(le)) {
      auto result = lb.write(le.msg, le.lvlw);
      if (result == Logbook::State::Err) std::cerr << "Failed\n";
    }
  } catch (...) {
    std::cerr << "Thread work exception\n";
  };
}

// main cycle
int main(int argc, char** argv) {
  std::signal(SIGINT, signal_handler);
  // parse args
  auto cfg = parse_args(argc, argv);
  if (!cfg) return 1;

  // logbook with args
  Logbook lb(cfg->filename, cfg->lvlw);
  SimpleQ<LogEntry> queue;

  // create a single thread with args
  std::thread writer(writer_func, std::ref(queue), std::ref(lb));

  std::cout << "Logger starter. Current importance level: "
            << cfg->lvlw.to_string()
            << ".\nEnter massage. Type 'quit' to exit.\n";
  std::string line;
  // start processing input
  while (std::getline(std::cin, line) && flag) {
    if (line == "quit") break;
    if (line.empty()) continue;

    LogEntry le{line, {}};
    if (line.size() > 5 && line[0] == '[') {
      auto pos = line.find(']');
      if (pos != std::string::npos) {
        std::string tag = line.substr(1, pos - 1);
        auto opt = LevelWrapper::from_string(tag);
        if (opt) {
          le.lvlw = opt.value();
          le.msg = line.substr(pos + 1);
        }
      }
    }
    queue.push(le);
  }

  queue.shutdown();
  writer.join();
  std::cout << "Logger stopped\n";

  return 0;
}
