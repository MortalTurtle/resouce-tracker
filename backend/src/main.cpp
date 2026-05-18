#include "app/app.hpp"
#include "trackers/cpu.hpp"
#include "trackers/memory.hpp"

int main() {
  using namespace resource_tracker;

  app::application app;
  app.emplace_tracker<trackers::cpu>();
  app.emplace_tracker<trackers::memory>();
  app.start();
}
