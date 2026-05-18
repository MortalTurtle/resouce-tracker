#pragma once
#include "trackers/tracker.hpp"

namespace resource_tracker::app {
class application {
  std::vector<std::unique_ptr<trackers::tracker>> trackers;

  json gather_tracked_data();

 public:
  application();  // TODO: make configurable externally, json or xml
  void start();
  template <std::derived_from<trackers::tracker> T, typename... Args>
  void emplace_tracker(Args&&... args) {
    trackers.push_back(std::make_unique<T>(std::forward<Args>(args)...));
  }
};
}  // namespace resource_tracker::app
