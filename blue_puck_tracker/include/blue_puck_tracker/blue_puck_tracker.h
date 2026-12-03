#ifndef BLUE_PUCK_TRACKER
#define BLUE_PUCK_TRACKER

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
#include <cv_bridge/cv_bridge.h>

/**
 * Example for detecting the centroid of a blue foam puck
 * Applied Robotics
 */
class BluePuckTracker : public rclcpp::Node
{
public:
    /**
     * constructor
     */
    BluePuckTracker();

    /**
     * Destructor
     */
    ~BluePuckTracker() = default;

private:
    /**
     * Callback for the /image_raw message
     * @param msg The message object
     */
    void imageCallback(sensor_msgs::msg::Image::SharedPtr msg);

    // Image 
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;

    // Upper and lower HSV limits 
    cv::Scalar lower_limit_ = {100, 150, 30};
    cv::Scalar upper_limit_ = {140, 255, 255};

    // Vandy gold color https://brand.vanderbilt.edu/color/
    cv::Scalar vandy_gold_ = {72, 146, 180};

};
#endif // BLUE_PUCK_TRACKER