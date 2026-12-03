#include <blue_puck_tracker/blue_puck_tracker.h>

BluePuckTracker::BluePuckTracker() : Node("blue_puck_tracker")
{
    image_sub_ = create_subscription<sensor_msgs::msg::Image>(
        "/image_raw", 10,
        std::bind(&BluePuckTracker::imageCallback, this, std::placeholders::_1));
}

void BluePuckTracker::imageCallback(sensor_msgs::msg::Image::SharedPtr msg)
{
    try
    {
        // get Image from ros2 message
        cv::Mat image = cv_bridge::toCvCopy(msg, "bgr8")->image;

        // convert to HSV
        cv::Mat hsv;
        cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);
        
        // Convert to a mask (black and white image where white = desired color, black = all other colors)
        cv::Mat mask;
        cv::inRange(hsv, lower_limit_, upper_limit_, mask);

        // Find Contours
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        // Check if contours were found
        if (contours.size() == 0) // No contours found
        {
            RCLCPP_INFO(this->get_logger(), "No object found");
        }
        else
        {
            // Find largest contour
            int largest_index = 0;
            double max_area = 0.0;
            for (int i = 0; i < contours.size(); i++) 
            {
                double area = cv::contourArea(contours[i]);
                if (area > max_area) {
                    max_area = area;
                    largest_index = i;
                }
            }
            
            if (max_area < 300) // filter out small contours
            {
                RCLCPP_INFO(this->get_logger(), "No object found");
            }
            else 
            {
                // Draw contours onto original image
                cv::drawContours(image, contours, largest_index, vandy_gold_, 2);

                // Find centroid of contour
                cv::Moments M = cv::moments(contours[largest_index]);

                // Prevent division by zero errors
                if (M.m00 != 0.0)
                {
                    // Calculate center in pixel coordinates
                    double u = M.m10 / M.m00;
                    double v = M.m01 / M.m00;

                    // Draw a crosshair at the puck center
                    cv::drawMarker(
                        image,
                        cv::Point(cvRound(u), cvRound(v)),
                        vandy_gold_,
                        cv::MARKER_CROSS,
                        20,
                        2);
                    
                    RCLCPP_INFO(this->get_logger(), "Found puck at u = %0.2f px, v = %0.2f px", u, v);
                }
            }
        }

        // show image
        cv::imshow("Mask", mask);
        cv::imshow("Object Detector", image);
        
        // delay for 1 ms
        cv::waitKey(1);
        
    }
    catch (const cv::Exception & ex)
    {
        RCLCPP_ERROR(get_logger(), "OpenCV error: %s", ex.what());
    }
}

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<BluePuckTracker>());
    rclcpp::shutdown();
    return 0;
}