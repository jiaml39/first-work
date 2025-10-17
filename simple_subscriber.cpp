/*#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class SimpleSubscriber : public rclcpp::Node
{
public:
    SimpleSubscriber() : Node("simple_subscriber")
    {
        // 创建订阅者，订阅"/greeting"话题
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "/greeting",
            10,  // 队列大小
            std::bind(&SimpleSubscriber::topic_callback, this, std::placeholders::_1));
        
        RCLCPP_INFO(this->get_logger(), "简单订阅者节点已启动，正在监听 /greeting 话题...");
    }

private:
    void topic_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        // 当收到消息时的回调函数
        RCLCPP_INFO(this->get_logger(), "收到消息: '%s'", msg->data.c_str());
    }
    
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);
    
    // 创建节点并保持运行
    auto node = std::make_shared<SimpleSubscriber>();
    rclcpp::spin(node);
    
    // 关闭ROS2
    rclcpp::shutdown();
    return 0;
}*/
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"  // 与发布者对应，接收Int32类型消息

class AverageCalculatorSubscriber : public rclcpp::Node
{
public:
    AverageCalculatorSubscriber() : Node("average_calculator_subscriber"),
                                    total_sum_(0),  // 初始化总和为0
                                    receive_count_(0)  // 初始化接收数量为0
    {
        // 订阅"/greeting"话题，接收Int32类型消息
        subscription_ = this->create_subscription<std_msgs::msg::Int32>(
            "/greeting",
            10,
            std::bind(&AverageCalculatorSubscriber::topic_callback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "平均值计算器已启动！正在监听随机数...");
    }

private:
    void topic_callback(const std_msgs::msg::Int32::SharedPtr msg)
    {
        // 累加总和、计数+1
        total_sum_ += msg->data;
        receive_count_++;
        
        // 计算平均值（用double确保小数精度）
        double average = static_cast<double>(total_sum_) / receive_count_;
        
        // 打印接收结果和实时平均值
        RCLCPP_INFO(this->get_logger(), "收到随机数: %d | 累计数量: %d | 累计总和: %d | 实时平均值: %.2f",
                    msg->data, receive_count_, total_sum_, average);
    }

    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
    int total_sum_;       // 存储接收数字的总和
    int receive_count_;   // 存储接收数字的总数量
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<AverageCalculatorSubscriber>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
