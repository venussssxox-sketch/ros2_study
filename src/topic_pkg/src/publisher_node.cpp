#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

int main(int argc, char **argv)
{
    // 1. 初始化 ROS 2
    rclcpp::init(argc, argv);

    // 2. 创建一个名为 "publisher_node" 的节点
    auto node = std::make_shared<rclcpp::Node>("publisher_node");

    // 3. 创建一个发布者，话题名为 "/mytopic"，队列长度为 10
    auto publisher = node->create_publisher<std_msgs::msg::String>("/mytopic", 10);

    // 4. 准备要发送的消息
    std_msgs::msg::String message;
    message.data = "Hello world!";

    // 5. 设置循环频率为 1Hz (每秒 1 次)
    rclcpp::Rate loop_rate(1);

    // 6. 只要 ROS 还在运行就循环
    while (rclcpp::ok())
    {
        // 发布消息
        publisher->publish(message);

        // 按照设置的频率休眠
        loop_rate.sleep();
    }

    // 7. 关闭 ROS 2
    rclcpp::shutdown();
    return 0;
}