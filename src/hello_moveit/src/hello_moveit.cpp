#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <termios.h>
#include <unistd.h>
#include <iostream>

// 获取键盘输入的辅助函数
char getKey()
{
  struct termios oldt, newt;
  char ch;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}

int main(int argc, char *argv[])
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("keyboard_control");
  auto logger = rclcpp::get_logger("keyboard_control");

  using moveit::planning_interface::MoveGroupInterface;
  MoveGroupInterface move_group_interface(node, "panda_arm");

  // 获取当前关节状态
  auto joint_model_group = move_group_interface.getCurrentState()->getJointModelGroup("panda_arm");
  auto joint_values = move_group_interface.getCurrentJointValues();

  RCLCPP_INFO(logger, "Use keys to control the robot: [q/w/e/a/s/d/z/x/c] for joints 1-6");

  while (rclcpp::ok())
  {
    char key = getKey();
    bool updated = false;

    switch (key)
    {
    case 'q': joint_values[0] += 0.1; updated = true; break; // Joint 1 +
    case 'a': joint_values[0] -= 0.1; updated = true; break; // Joint 1 -
    case 'w': joint_values[1] += 0.1; updated = true; break; // Joint 2 +
    case 's': joint_values[1] -= 0.1; updated = true; break; // Joint 2 -
    case 'e': joint_values[2] += 0.1; updated = true; break; // Joint 3 +
    case 'd': joint_values[2] -= 0.1; updated = true; break; // Joint 3 -
    case 'z': joint_values[3] += 0.1; updated = true; break; // Joint 4 +
    case 'x': joint_values[3] -= 0.1; updated = true; break; // Joint 4 -
    case 'c': joint_values[4] += 0.1; updated = true; break; // Joint 5 +
    case 'v': joint_values[4] -= 0.1; updated = true; break; // Joint 5 -
    case 'r': joint_values[5] += 0.1; updated = true; break; // Joint 6 +
    case 'f': joint_values[5] -= 0.1; updated = true; break; // Joint 6 -
    case '\x03': // Ctrl+C to exit
      rclcpp::shutdown();
      return 0;
    default:
      RCLCPP_WARN(logger, "Invalid key pressed!");
      break;
    }

    if (updated)
    {
      move_group_interface.setJointValueTarget(joint_values);
      if (move_group_interface.move())
      {
        RCLCPP_INFO(logger, "Moved to new joint positions.");
      }
      else
      {
        RCLCPP_ERROR(logger, "Failed to move to new joint positions.");
      }
    }
  }

  rclcpp::shutdown();
  return 0;
}