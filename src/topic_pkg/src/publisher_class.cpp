#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

// 定义一个类叫做 PublisherNode，它继承自 rclcpp::Node
class PublisherNode : public rclcpp::Node
{
public:
    // 构造函数
    PublisherNode() : Node("publisher_node")
    {
        // 1. 创建发布者，话题名为 "/mytopic"（注意：保持和你之前的订阅者话题一致）
        publisher_ = this->create_publisher<std_msgs::msg::String>("/mytopic", 10);

        // 2. 创建定时器：每隔 1000 毫秒（1 秒），自动调用一次内部的 publishMessage 函数
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(1000),
            std::bind(&PublisherNode::publishMessage, this)
        );
    }

private:
    // 内部的发布消息函数
    void publishMessage()
    {
        message_.data = "Hello World!";
        // 使用前面创建好的发布者把消息扔进总线
        publisher_->publish(message_);
    }

    // 类内部的三个数组成员（变量）
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    std_msgs::msg::String message_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    // 初始化 ROS 2
    rclcpp::init(argc, argv);

    // 实例化我们自己写的那个“发布者类”
    auto node = std::make_shared<PublisherNode>();

    // 让节点保持活性，并随时听候“定时器”的召唤
    rclcpp::spin(node);

    // 关闭 ROS 2
    rclcpp::shutdown();
    return 0;
}