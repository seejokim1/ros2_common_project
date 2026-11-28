# ROS 2 Common Project

C++ ROS 2 Action example compatible with ROS 2 Humble (Ubuntu 22.04) and Jazzy (Ubuntu 24.04).

## Requirements

Install ROS 2, colcon, and rosdep for your distribution.

## Build

```bash
source /opt/ros/$ROS_DISTRO/setup.bash
mkdir -p ~/ros2_common_ws/src
cd ~/ros2_common_ws/src
git clone https://github.com/seejokim1/ros2_common_project.git
cd ~/ros2_common_ws
rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install
source install/setup.bash
```

## Run

Terminal 1:
```bash
source /opt/ros/$ROS_DISTRO/setup.bash
source ~/ros2_common_ws/install/setup.bash
ros2 run my_robot_action count_until_server
```

Terminal 2:
```bash
source /opt/ros/$ROS_DISTRO/setup.bash
source ~/ros2_common_ws/install/setup.bash
ros2 run my_robot_action count_until_client
```

The client requests counting to 5 at 1-second intervals.
The server sends feedback and the final result.

## Project structure

- my_robot_interfaces/action/CountUntil.action
- my_robot_action/src/count_until_server.cpp
- my_robot_action/src/count_until_client.cpp
- Each package contains CMakeLists.txt and package.xml.

Upload the **contents** of this folder to the GitHub repository root.
Do not upload the ZIP as a single file if you want GitHub to show the source tree.
