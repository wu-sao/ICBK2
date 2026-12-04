# delivery_car
快递配送小车综合项目 ROS2 TF坐标变换实验

广播小车底盘`base_link`到雷达`laser_link`的静态坐标变换
雷达安装位置：x=0.2m，z=0.1m，无旋转。

```bash
colcon build --packages-select delivery_car
source install/setup.bash
