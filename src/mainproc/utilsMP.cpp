#include "utilsMP.h"

std::optional<Config> parse_args(int argc, char** argv) noexcept {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0]
              << " <logfile name> [--level LEVEL in (HIGH, MID, LOW) ]\n";
    return std::nullopt;
  }
  Config cfg{};
  try {
    cfg.filename = argv[1];
    for (int i = 2; i < argc; i++) {
      std::string curr_arg = argv[i];
      if (curr_arg == "--level" && i + 1 < argc) {
        auto opt = logbook::LevelWrapper::from_string(argv[i + 1]);
        if (opt)
          cfg.lvlw = opt.value();
        else {
          std::cerr << "Could not recognize importance level\n";
          return std::nullopt;
        }
      }
    }
  } catch (...) {
    return Config{};
  }
  return cfg;
}