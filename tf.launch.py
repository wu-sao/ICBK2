from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ros2_tf_demo',
            executable='tf_broadcaster',
            name='tf_broadcaster'
        )
    ])
