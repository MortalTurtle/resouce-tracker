#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>

#include "external/nlohmann/json.hpp"
#include "memory.hpp"

namespace resource_tracker::trackers {

namespace {

struct memory_stats {
  uint64_t total_kb;
  uint64_t available_kb;
  double usage_percent;
};

void to_json(json& j, const memory_stats& stat) {
  j = json{{"total_kb", stat.total_kb},
           {"available_kb", stat.available_kb},
           {"usage_percent", stat.usage_percent}};
}

memory_stats stat;

void read_meminfo(memory_stats& stats) {
  std::ifstream meminfo("/proc/meminfo");
  if (!meminfo.is_open()) return;
  std::string line;
  uint64_t total = 0;
  uint64_t available = 0;
  while (std::getline(meminfo, line)) {
    if (line.starts_with("MemTotal:")) {
      std::istringstream iss(line.substr(line.find(':') + 1));
      iss >> total;
    }
    if (line.starts_with("MemAvailable:")) {
      std::istringstream iss(line.substr(line.find(':') + 1));
      iss >> available;
    }
    if (total > 0 && available > 0) break;
  }
  stats.total_kb = total;
  stats.available_kb = available;
  if (total > 0) stats.usage_percent = 100.0 * (total - available) / total;
}
}  // namespace

memory::memory() { read_meminfo(stat); }

json memory::get_stats() {
  read_meminfo(stat);
  return stat;
}

}  // namespace resource_tracker::trackers
