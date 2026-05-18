#include "app.hpp"
#include "external/nlohmann/json.hpp"
#include "external/yhirose/httplib.h"

namespace resource_tracker::app {
namespace {
void add_cors_headers(httplib::Response& res) {
  res.set_header("Access-Control-Allow-Origin", "*");
  res.set_header("Access-Control-Allow-Methods", "GET, OPTIONS");
  res.set_header("Access-Control-Allow-Headers", "Content-Type");
}
}  // namespace

application::application() {}

json application::gather_tracked_data() {
  json tracked;
  for (auto& tracker : trackers) {
    auto data = tracker->get_stats();
    tracked[tracker->name()] = data;
  }
  return tracked;
}

void application::start() {
  httplib::Server server;

  server.Get("/api/v1/metrics",
             [this](const httplib::Request&, httplib::Response& res) {
               add_cors_headers(res);
               json data = gather_tracked_data();
               res.set_content(data.dump(), "application/json");
             });

  server.Get("/api/v1/ping",
             [](const httplib::Request&, httplib::Response& res) {
               add_cors_headers(res);
               res.set_content("pong", "text/plain");
             });

  std::cout << "Server started on http://localhost:8081" << std::endl;
  std::cout << "Use http://localhost:8081/api/v1/metrics to get statistics"
            << std::endl;
  if (!server.listen("0.0.0.0", 8081)) {
    std::cerr << "Failed to start server! Port might be in use." << std::endl;
    std::cerr << "Error: " << strerror(errno) << std::endl;
  }
}
}  // namespace resource_tracker::app
