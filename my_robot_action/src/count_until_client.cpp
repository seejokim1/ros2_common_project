#include <chrono>
#include <functional>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_robot_interfaces/action/count_until.hpp"

using namespace std::chrono_literals;
using CountUntil = my_robot_interfaces::action::CountUntil;
using GoalHandle = rclcpp_action::ClientGoalHandle<CountUntil>;

class CountUntilClient : public rclcpp::Node {
public:
  CountUntilClient() : Node("count_until_client") {
    client_ = rclcpp_action::create_client<CountUntil>(this, "count_until");
  }
  void send_goal() {
    if (!client_->wait_for_action_server(10s)) {
      RCLCPP_ERROR(get_logger(), "Action server unavailable");
      rclcpp::shutdown();
      return;
    }
    CountUntil::Goal goal;
    goal.target_number = 5;
    goal.period = 1.0f;
    rclcpp_action::Client<CountUntil>::SendGoalOptions options;
    options.feedback_callback =
      [this](GoalHandle::SharedPtr, const std::shared_ptr<const CountUntil::Feedback> feedback) {
        RCLCPP_INFO(get_logger(), "Feedback: %d", feedback->current_number);
      };
    options.result_callback = [this](const GoalHandle::WrappedResult & result) {
      if (result.code == rclcpp_action::ResultCode::SUCCEEDED)
        RCLCPP_INFO(get_logger(), "Result: %d", result.result->reached_number);
      else
        RCLCPP_WARN(get_logger(), "Goal did not succeed");
      rclcpp::shutdown();
    };
    client_->async_send_goal(goal, options);
  }
private:
  rclcpp_action::Client<CountUntil>::SharedPtr client_;
};
int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  auto node = std::make_shared<CountUntilClient>();
  node->send_goal();
  rclcpp::spin(node);
  return 0;
}
