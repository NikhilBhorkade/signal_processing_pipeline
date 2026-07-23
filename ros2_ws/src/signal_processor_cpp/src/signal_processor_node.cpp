#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>
#include <signal_interfaces/msg/sensor_data.hpp>

#include "filters/moving_average.hpp"

#include <memory>

using std::placeholders::_1;

class SignalProcessor : public rclcpp::Node
{
public:
    SignalProcessor()
        : Node("signal_processor"),
          filter_(5)   // Moving average window size = 5
    {
        publisher_ =
            create_publisher<signal_interfaces::msg::SensorData>(
                "/filtered_signal", 10);

        subscription_ =
            create_subscription<std_msgs::msg::Float64>(
                "/raw_signal",
                10,
                std::bind(&SignalProcessor::callback, this, _1));

        RCLCPP_INFO(get_logger(), "Signal Processor Started");
    }

private:
    void callback(const std_msgs::msg::Float64::SharedPtr msg)
    {
        signal_interfaces::msg::SensorData output;

        output.stamp = now();
        output.raw_signal = msg->data;

        // Apply Moving Average Filter
        output.filtered_signal = filter_.update(msg->data, 0.01);

        output.dt = 0.01;

        publisher_->publish(output);

        RCLCPP_INFO(
            get_logger(),
            "Raw: %.2f  Filtered: %.2f",
            output.raw_signal,
            output.filtered_signal);
    }

    rclcpp::Publisher<signal_interfaces::msg::SensorData>::SharedPtr publisher_;
    rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subscription_;

    // Moving Average Filter object
    signal_processing::MovingAverage<double> filter_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<SignalProcessor>());

    rclcpp::shutdown();

    return 0;
}