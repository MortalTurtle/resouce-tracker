#pragma once
#include "external/nlohmann/json_fwd.hpp"
using json = nlohmann::json;

namespace resource_tracker::trackers {

class tracker {
 public:
  virtual ~tracker() {}
  virtual json get_stats() = 0;
  virtual std::string name() const = 0;
};
}  // namespace resource_tracker::trackers
