#include <cstdint>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "cpu.hpp"
#include "external/nlohmann/json.hpp"

namespace resource_tracker::trackers {
namespace {

struct raw_usage_data {
  uint64_t total;
  uint64_t idle;
};

struct core_stats {
  int32_t core_id;
  double usage_percent = 0;
  uint64_t frequency_mhz = 0;
};

struct cpu_stats {
  double usage_percent = 0;
  std::vector<core_stats> cores;
  double temperature_celsius = 0;
  uint64_t total_cores = 0;
  std::string model_name;
};

void to_json(json& j, const core_stats& stat) {
  j = json{
      {"id", stat.core_id},
      {"usage_percent", stat.usage_percent},
      {"frequency_mhz", stat.frequency_mhz},
  };
}

void to_json(json& j, const cpu_stats& stat) {
  j = json{
      {"usage_percent", stat.usage_percent},
      {"cores_stats", stat.cores},
      {"temperature_celsius", stat.temperature_celsius},
      {"total_cores", stat.total_cores},
      {"model_name", stat.model_name},
  };
}

std::unordered_map<int32_t, raw_usage_data> prev_usage_by_core_id;
raw_usage_data prev_usage;
cpu_stats stat;

void set_model_name(cpu_stats& stat) {
  std::string line;
  std::ifstream cpuinfo("/proc/cpuinfo");
  while (std::getline(cpuinfo, line))
    if (line.find("model name") != std::string::npos) {
      size_t c = line.find(':');
      stat.model_name = line.substr(c + 2);  // skip ": "
      break;
    }
}

raw_usage_data parse_usage(const std::string& line) {
  std::istringstream iss(line);
  std::string header;
  uint64_t user, nice, system, idle, iowait, irq, softirq, steal;
  iss >> header >> user >> nice >> system >> idle >> iowait >> irq >> softirq >>
      steal;

  uint64_t total = user + nice + system + idle + iowait + irq + softirq + steal;
  uint64_t idle_total = idle + iowait;
  return {total, idle_total};
}

void read_proc_stat(raw_usage_data& total,
                    std::unordered_map<int32_t, raw_usage_data>& cores) {
  std::ifstream stat_file("/proc/stat");
  std::string line;
  while (std::getline(stat_file, line)) {
    if (line.starts_with("cpu ")) {
      total = parse_usage(line);
    } else if (line.starts_with("cpu")) {
      size_t space = line.find(' ');
      int32_t id = std::stoi(line.substr(3, space - 3));
      cores[id] = parse_usage(line);
    }
  }
}

void fill_frequency(cpu_stats& stats) {
  for (auto& core : stats.cores) {
    std::ifstream freq_file("/sys/devices/system/cpu/cpu" +
                            std::to_string(core.core_id) +
                            "/cpufreq/scaling_cur_freq");
    if (!freq_file.is_open()) continue;
    uint64_t khz;
    freq_file >> khz;
    core.frequency_mhz = khz / 1000.0;
  }
}

void fill_temp(cpu_stats& stats) {
  std::ifstream temp("/sys/class/thermal/thermal_zone0/temp");
  if (!temp.is_open()) return;
  double t;
  temp >> t;
  stats.temperature_celsius = t / 1000.0;
}
}  // namespace
cpu::cpu() {
  set_model_name(stat);
  read_proc_stat(prev_usage, prev_usage_by_core_id);
}

json cpu::get_stats() {
  raw_usage_data current_total;
  std::unordered_map<int32_t, raw_usage_data> current_cores;
  read_proc_stat(current_total, current_cores);
  uint64_t total_diff = current_total.total - prev_usage.total;
  uint64_t idle_diff = current_total.idle - prev_usage.idle;
  if (total_diff > 0)
    stat.usage_percent = 100.0 * (total_diff - idle_diff) / total_diff;
  stat.cores.clear();
  for (const auto& [core_id, usage_data] : current_cores) {
    core_stats cs;
    cs.core_id = core_id;
    cs.usage_percent = 0.0;
    cs.frequency_mhz = 0;
    const auto& prev_core = prev_usage_by_core_id[core_id];
    uint64_t core_total_diff = usage_data.total - prev_core.total;
    uint64_t core_idle_diff = usage_data.idle - prev_core.idle;
    if (core_total_diff > 0)
      cs.usage_percent =
          100.0 * (core_total_diff - core_idle_diff) / core_total_diff;
    stat.cores.push_back(cs);
  }
  stat.total_cores = stat.cores.size();
  fill_frequency(stat);
  fill_temp(stat);
  prev_usage = current_total;
  prev_usage_by_core_id = current_cores;
  return stat;
}
}  // namespace resource_tracker::trackers
