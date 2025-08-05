# mtt_ros2

ROS2 wrapper for the Multitarget-tracker library.

## Build

To build the package, you need to have ROS2 installed.
You also need to build and install the `Multitarget-tracker` library first.

```bash
# Build and install Multitarget-tracker
cd <path_to_multitarget_tracker>
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=<path_to_install_dir>
make install

# Build the ROS2 workspace
cd <path_to_ros2_ws>
source /opt/ros/humble/setup.bash
source <path_to_install_dir>/setup.bash
colcon build --packages-select mtt_ros2 mtt_ros2_msgs
```

## Run

To run the node, you can use the launch file:

```bash
source <path_to_ros2_ws>/install/setup.bash
ros2 launch mtt_ros2 mtt_ros2.launch.py
```

## Topics

### Subscriptions

*   `/image_raw` (`sensor_msgs/msg/Image`): Input image stream.

### Publications

*   `/image_annotated` (`sensor_msgs/msg/Image`): Output image with tracked objects annotated.
*   `/tracked_objects` (`mtt_ros2_msgs/msg/TrackedObjectArray`): Array of tracked objects.
