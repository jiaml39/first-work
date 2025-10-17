/*#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <chrono>

using namespace std::chrono_literals;

class SimplePublisher : public rclcpp::Node
{
public:
    SimplePublisher() : Node("simple_publisher")
    {
        // 创建发布者，发布到"/greeting"话题，消息类型为String，队列大小为10
        publisher_ = this->create_publisher<std_msgs::msg::String>("/greeting", 10);
        
        // 创建定时器，每秒发布一次消息
        timer_ = this->create_wall_timer(
            1000ms,  // 1秒
            std::bind(&SimplePublisher::timer_callback, this));
        
        RCLCPP_INFO(this->get_logger(), "简单发布者节点已启动！");
    }

private:
    void timer_callback()
    {
        // 创建消息
        auto message = std_msgs::msg::String();
        message.data = "你好，ROS2！时间: " + std::to_string(this->get_clock()->now().seconds());
        
        // 发布消息
        publisher_->publish(message);
        RCLCPP_INFO(this->get_logger(), "发布消息: '%s'", message.data.c_str());
    }
    
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    // 初始化ROS2
    rclcpp::init(argc, argv);
    
    // 创建节点并保持运行
    auto node = std::make_shared<SimplePublisher>();
    rclcpp::spin(node);
    
    // 关闭ROS2
    rclcpp::shutdown();
    return 0;
}*/
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"  // 改用Int32类型传输数字
#include <chrono>
#include <random>  // 随机数生成头文件

using namespace std::chrono_literals;

class RandomNumberPublisher : public rclcpp::Node
{
public:
    RandomNumberPublisher() : Node("random_number_publisher")
    {
        // 创建发布者，话题仍为"/greeting"，消息类型改为Int32（传输整数）
        publisher_ = this->create_publisher<std_msgs::msg::Int32>("/greeting", 10);
        
        // 初始化随机数生成器（以系统时间为种子，确保每次运行随机数不同）
        std::random_device rd;
        gen_ = std::mt19937(rd());
        dist_ = std::uniform_int_distribution<>(1, 100);  // 生成1-100的随机整数
        
        // 1秒定时器，触发发布逻辑
        timer_ = this->create_wall_timer(
            1000ms,
            std::bind(&RandomNumberPublisher::timer_callback, this));

        RCLCPP_INFO(this->get_logger(), "随机数字发布者已启动！每秒发布1个1-100的随机数");
    }

private:
    void timer_callback()
    {
        auto message = std_msgs::msg::Int32();
        message.data = dist_(gen_);  // 生成随机数并赋值给消息
        
        publisher_->publish(message);
        RCLCPP_INFO(this->get_logger(), "发布随机数: %d", message.data);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
    std::mt19937 gen_;  // 随机数生成引擎
    std::uniform_int_distribution<> dist_;  // 均匀分布器
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RandomNumberPublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
