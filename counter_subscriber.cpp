#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

class CounterSubscriber : public rclcpp::Node
{
public:
    CounterSubscriber() : Node("counter_subscriber")
    {
        // 创建订阅者
        subscription_ = this->create_subscription<std_msgs::msg::Int32>(
            "/number",
            10,
            std::bind(&CounterSubscriber::topic_callback, this, std::placeholders::_1));
        
        RCLCPP_INFO(this->get_logger(), "计数器订阅者已启动！");
    }

private:
    void topic_callback(const std_msgs::msg::Int32::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "收到数字: %d", msg->data);
        
        // 简单处理：如果是偶数，打印特殊消息
        if (msg->data % 2 == 0) {
            RCLCPP_INFO(this->get_logger(), "这是一个偶数！");
        }
    }
    
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<CounterSubscriber>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}