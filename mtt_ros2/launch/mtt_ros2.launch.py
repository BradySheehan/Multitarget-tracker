from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='mtt_ros2',
            executable='mtt_ros2_node',
            name='mtt_ros2_node',
            output='screen',
            emulate_tty=True,
            parameters=[
                # Add parameters here if needed
            ]
        )
    ])
