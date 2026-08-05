#pragma once

#include <rclcpp/rclcpp.hpp>

#include <sensor_msgs/msg/nav_sat_fix.hpp>
#include <nmea_msgs/msg/sentence.hpp>

namespace nmea_generator {

class NmeaGenerator : public rclcpp::Node
{
public:
    NmeaGenerator(const rclcpp::NodeOptions & node_options);

private:
    void callbackNavSatFix(const sensor_msgs::msg::NavSatFix::ConstSharedPtr navsatfix_msg);

    rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr nav_sat_fix_sub_;
    rclcpp::Publisher<nmea_msgs::msg::Sentence>::SharedPtr nmea_pub_;
};

} // namespace nmea_generator
