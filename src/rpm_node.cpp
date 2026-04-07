#include <rclcpp/rclcpp.hpp>
#include <thread>
#include <chrono>
#include "rpm_calculator/encoder.hpp"

using namespace std::chrono_literals;

class RPMNode : public rclcpp::Node
{
public:
    RPMNode() : Node("rpm_node"), last_ticks(0)
    {
        timer_ = this->create_wall_timer(
            20ms, std::bind(&RPMNode::calculate_rpm, this));

        // Simulate ISR
        std::thread([](){
            while(true){
                encoder_isr();
                std::this_thread::sleep_for(std::chrono::microseconds(100));
            }
        }).detach();
    }

private:
    void calculate_rpm()
    {
    uint32_t current_ticks = tick_count.load();  // safe read

    uint32_t delta = current_ticks - last_ticks;
    last_ticks = current_ticks;

    const float TICKS_PER_REV = 1000.0;  // adjust

    float rpm = (delta / TICKS_PER_REV) * (60.0 / 0.02);

    RCLCPP_INFO(this->get_logger(), "RPM: %.2f", rpm);
    }

    rclcpp::TimerBase::SharedPtr timer_;
    uint32_t last_ticks;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<RPMNode>());
    rclcpp::shutdown();
    return 0;
}



