#pragma once
#include "tracker.hpp"

namespace resource_tracker::trackers {
class memory : public tracker {
 public:
  memory();
  json get_stats();
  std::string name() const { return "memory"; }
};

}  // namespace resource_tracker::trackers
