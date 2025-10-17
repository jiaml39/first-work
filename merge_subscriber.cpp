#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>  // /greeting话题的消息类型
#include <std_msgs/msg/int32.hpp>  // /number话题的消息类型

// 定义节点类，继承自ROS2的Node基类
class MergeSubscriberNode : public rclcpp::Node {
public:
    // 构造函数：初始化节点名称+创建订阅者
    MergeSubscriberNode() : Node("merge_subscriber_node") {
        // 1. 订阅/greeting话题（队列大小10，收到消息触发greeting_callback函数）
        greeting_subscriber_ = this->create_subscription<std_msgs::msg::String>(
            "/greeting", 10, 
            std::bind(&MergeSubscriberNode::greeting_callback, this, std::placeholders::_1)
        );

        // 2. 订阅/number话题（队列大小10，收到消息触发number_callback函数）
        number_subscriber_ = this->create_subscription<std_msgs::msg::Int32>(
            "/number", 10, 
            std::bind(&MergeSubscriberNode::number_callback, this, std::placeholders::_1)
        );

        RCLCPP_INFO(this->get_logger(), "多话题合并订阅节点已启动！");
    }

private:
    // -------------------------- 回调函数：处理收到的消息 --------------------------
    // 处理/greeting话题的消息
    void greeting_callback(const std_msgs::msg::String::SharedPtr msg) {
        last_greeting_ = msg->data;  // 保存最新的问候消息
        merge_and_print();           // 尝试合并消息并打印
    }

    // 处理/number话题的消息
    void number_callback(const std_msgs::msg::Int32::SharedPtr msg) {
        last_number_ = msg->data;    // 保存最新的数字消息
        merge_and_print();           // 尝试合并消息并打印
    }

    // -------------------------- 辅助函数：合并并打印消息 --------------------------
    void merge_and_print() {
        // 只有两个话题都收到过消息，才合并打印
        if (!last_greeting_.empty() && last_number_ != -1) {
            RCLCPP_INFO(
                this->get_logger(), 
                "合并消息：%s → 编号：%d", 
                last_greeting_.c_str(), last_number_
            );
            // （可选）打印后重置，避免重复合并；若要持续用最新值，可删除这两行
            last_greeting_ = "";
            last_number_ = -1;
        }
    }

    // -------------------------- 成员变量：保存订阅者和消息 --------------------------
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr greeting_subscriber_;  // /greeting订阅者
    rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr number_subscriber_;    // /number订阅者
    std::string last_greeting_ = "";  // 保存最新问候消息
    int last_number_ = -1;            // 保存最新数字消息（-1表示未收到）
};

// -------------------------- 主函数：初始化ROS2并启动节点 --------------------------
int main(int argc, char *argv[]) {
    rclcpp::init(argc, argv);                  // 初始化ROS2环境
    auto node = std::make_shared<MergeSubscriberNode>();  // 创建节点实例
    rclcpp::spin(node);                        // 循环运行节点（处理回调）
    rclcpp::shutdown();                       // 关闭ROS2环境
    return 0;
}
