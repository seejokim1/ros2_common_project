#include <chrono>
#include <functional>
#include <memory>
#include <thread>
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "my_robot_interfaces/action/count_until.hpp"

using CountUntil = my_robot_interfaces::action::CountUntil;
using GoalHandle = rclcpp_action::ServerGoalHandle<CountUntil>;

class CountUntilServer : public rclcpp::Node {
public:
  CountUntilServer() : Node("count_until_server") {
    using namespace std::placeholders;
    server_ = rclcpp_action::create_server<CountUntil>(
      this, "count_until",
      std::bind(&CountUntilServer::handle_goal, this, _1, _2),
      std::bind(&CountUntilServer::handle_cancel, this, _1),
      std::bind(&CountUntilServer::handle_accepted, this, _1));
  }
private:
  rclcpp_action::Server<CountUntil>::SharedPtr server_;
  rclcpp_action::GoalResponse handle_goal(
      const rclcpp_action::GoalUUID &,
      std::shared_ptr<const CountUntil::Goal> goal) {
    if (goal->target_number < 0 || goal->period <= 0.0f)
      return rclcpp_action::GoalResponse::REJECT;
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }
  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandle>) {
    return rclcpp_action::CancelResponse::ACCEPT;
  }
  void handle_accepted(const std::shared_ptr<GoalHandle> goal_handle) {
    std::thread([this, goal_handle]() { execute(goal_handle); }).detach();
  }
  void execute(const std::shared_ptr<GoalHandle> goal_handle) {
    const auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<CountUntil::Feedback>();
    auto result = std::make_shared<CountUntil::Result>();
    for (int i = 1; i <= goal->target_number; ++i) {
      if (goal_handle->is_canceling()) {
        result->reached_number = i - 1;
        goal_handle->canceled(result);
        return;
      }
      std::this_thread::sleep_for(std::chrono::duration<double>(goal->period));
      feedback->current_number = i;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(get_logger(), "Count: %d", i);
    }
    result->reached_number = goal->target_number;
    goal_handle->succeed(result);
  }
};
int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CountUntilServer>());
  rclcpp::shutdown();
  return 0;
}
