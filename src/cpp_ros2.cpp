// Standard Includes

#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "raylib.h"

#include "rclcpp/rclcpp.hpp"
#include "rclcpp/executors/multi_threaded_executor.hpp"

// Extra Includes
#include "global_dev_utils/diagnostic_utils.hpp"

// Message Includes
#include "std_msgs/msg/string.hpp"

// Custom Message Includes
#include "autodrive_msgs/msg/vehicle_state.hpp"

#include <thread>

using std::placeholders::_1;
using namespace std::chrono_literals;

class CppROS2 : public rclcpp::Node {
public:
  CppROS2() : Node("cpp_ros2") {
    count_ = 0;
    // Publishers
    publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);

    // Subscribers
    subscription_ = this->create_subscription<std_msgs::msg::String>(
        "topic", 10, std::bind(&CppROS2::topic_callback, this, _1));
    // Service Servers

    // Service Clients

    // Action Servers

    // Action Clients

    // Timers
    timer_ = rclcpp::create_timer(this, this->get_clock(), 500ms,
                                  std::bind(&CppROS2::timer_callback, this));

    // Diagnostics
    diagnostic_timer_ =
        rclcpp::create_timer(this, this->get_clock(), 500ms,
                             std::bind(&CppROS2::diagnostic_callback, this));
    diagnostic_array = init_diagnostic_array(this->get_name(), "QAD");
    diagnostic_publisher_ =
        this->create_publisher<diagnostic_msgs::msg::DiagnosticArray>(
            "diagnostics", 10);
  }

private:
  void timer_callback() {
    auto message = std_msgs::msg::String();
    message.data = "Hello, world! " + std::to_string(count_++);
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }

  void topic_callback(const std_msgs::msg::String &msg) const {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg.data.c_str());
  }

  // Global (Node) variables
  size_t count_;

  // Timers
  rclcpp::TimerBase::SharedPtr timer_;

  // Publishers
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;

  // Subscribers
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;

  // Service Servers

  // Service Clients

  // Action Servers

  // Action Clients

  // Diagnostics
  rclcpp::TimerBase::SharedPtr diagnostic_timer_;
  diagnostic_msgs::msg::DiagnosticArray diagnostic_array;
  rclcpp::Publisher<diagnostic_msgs::msg::DiagnosticArray>::SharedPtr diagnostic_publisher_;

  void diagnostic_callback() {
    using diagnostic_msgs::msg::DiagnosticStatus;
    uint8_t level = DiagnosticStatus::OK; // Set this to WARN, ERROR, or STALE if something goes wrong
    std::string msg; // Title message for this diag item

    set_diagnostic_status(diagnostic_array, level, msg);

    std::vector<std::pair<std::string, std::string>> diagnostic_keyvalues = {
      {"count", std::to_string(count_)},
      {"key1", "value1"},
      {"key2", "value2"},
      {"key3", "value3"}
    };

    set_diagnostic_kvs(diagnostic_array, diagnostic_keyvalues);
    diagnostic_array.header.stamp = this->now();
    diagnostic_publisher_->publish(diagnostic_array);
  }
};

int main(int argc, char *argv[]) {
  printf("Initializing\n");
  rclcpp::init(argc, argv);

  printf("Creating node\n");
  auto node = std::make_shared<CppROS2>();
  printf("Created node\n");

  rclcpp::executors::MultiThreadedExecutor exec(rclcpp::ExecutorOptions(), 1);
  exec.add_node(node);

  printf("Added node\n");

  std::thread exec_thread([&] () {	
	exec.spin();
	});

  printf("Node is running\n");

  //------------------------------------------------------------------------------
  // Rendering

  // This should just make a window appear

  const char *title = "hmi_test";

  SetConfigFlags(FLAG_VSYNC_HINT);
  InitWindow(800, 800, title);
  SetWindowMinSize(640, 640);
  SetTargetFPS(30);

  while (!WindowShouldClose()) {
	  BeginDrawing();
	  ClearBackground(MAROON);
	  EndDrawing();
  }

  CloseWindow();

  if (exec_thread.joinable())
	  exec_thread.join();

  rclcpp::shutdown();

  return 0;
}
