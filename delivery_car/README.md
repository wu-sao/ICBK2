# delivery_car
快递配送小车综合项目 ROS2 TF坐标变换实验

广播小车底盘`base_link`到雷达`laser_link`的静态坐标变换
雷达安装位置：x=0.2m，z=0.1m，无旋转。

```bash
colcon build --packages-select delivery_car
source install/setup.bash

ros2 run delivery_car tf_broadcaster

ros2 topic echo /tf

rviz2
Fixed Frame 设置为 base_link，添加TF插件


## ④ 文件名：`delivery_car/delivery_car/tf_broadcaster_node.py`
```python
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster
import math

class TFBroadcaster(Node):
    def __init__(self):
        super().__init__('tf_broadcaster_node')
        self.tf_broadcaster = TransformBroadcaster(self)
        self.timer = self.create_timer(0.1, self.publish_tf)

    def publish_tf(self):
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = "base_link"
        t.child_frame_id = "laser_link"

        # 雷达相对底盘：x=0.2m，z=0.1m，无旋转
        t.transform.translation.x = 0.2
        t.transform.translation.y = 0.0
        t.transform.translation.z = 0.1

        t.transform.rotation.x = 0.0
        t.transform.rotation.y = 0.0
        t.transform.rotation.z = 0.0
        t.transform.rotation.w = 1.0

        self.tf_broadcaster.sendTransform(t)

def main():
    rclpy.init()
    node = TFBroadcaster()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == "__main__":
    main()
