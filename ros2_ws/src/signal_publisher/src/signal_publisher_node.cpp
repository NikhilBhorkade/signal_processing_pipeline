#include <chrono>
#include <random>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>

using namespace std::chrono_literals;

class SignalPublisher : public rclcpp::Node
{
public:

    SignalPublisher()
    : Node("signal_publisher"),
      generator_(std::random_device{}()),
      distribution_(0.0,100.0)
    {
        publisher_ =
            create_publisher<std_msgs::msg::Float64>(
                "/raw_signal",
                10);

        timer_ =
            create_wall_timer(
                100ms,
                std::bind(
                    &SignalPublisher::publishSignal,
                    this));

        RCLCPP_INFO(get_logger(),"Signal Publisher Started");
    }

private:

    void publishSignal()
    {
        std_msgs::msg::Float64 msg;

        msg.data = distribution_(generator_);

        publisher_->publish(msg);

        RCLCPP_INFO(
            get_logger(),
            "Raw Signal : %.2f",
            msg.data);
    }

    rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;

    rclcpp::TimerBase::SharedPtr timer_;

    std::mt19937 generator_;

    std::uniform_real_distribution<double> distribution_;
};

int main(int argc,char **argv)
{
    rclcpp::init(argc,argv);

    rclcpp::spin(std::make_shared<SignalPublisher>());

    rclcpp::shutdown();

    return 0;
}
