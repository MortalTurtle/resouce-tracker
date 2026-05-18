#pragma once

#include "tracker.hpp"

namespace resource_tracker::trackers {
class cpu : public tracker {
 public:
  cpu();
  json get_stats();
  std::string name() const { return "cpu"; }
};
}  // namespace resource_tracker::trackers
