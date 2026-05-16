#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

// 使用全局变量来存放节点指针，以便在回调函数中使用
std::shared_ptr<rclcpp::Node> node;

// 订阅者回调函数：当收到话题消息时，自动触发这个函数
void callback(const std_msgs::msg::String::SharedPtr msg)
{
    RCLCPP_INFO(node->get_logger(), "Receive: '%s'", msg->data.c_str());
}

int main(int argc, char **argv)
{
    // 初始化 ROS 2
    rclcpp::init(argc, argv);

    // 创建名为 "subscriber_node" 的节点
    node = std::make_shared<rclcpp::Node>("subscriber_node");

    // 创建订阅者：
    // 监听话题 "my_topic"，队列深度为 10，收到消息后丢给 callback 函数处理
    // 注意：话题名要和你的发布者完全一致。如果发布者是 "/mytopic"，这里也要改成 "/mytopic"
    auto subscriber = node->create_subscription<std_msgs::msg::String>(
        "/mytopic",
        10,
        &callback);

    // 让节点进入“死循环”监听状态，不加这一行的话，程序运行完马上就退出了
    rclcpp::spin(node);

    // 关闭 ROS 2
    rclcpp::shutdown();
    return 0;
}