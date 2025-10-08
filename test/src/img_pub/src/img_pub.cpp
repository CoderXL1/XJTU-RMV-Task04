#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.h"
#include "opencv2/opencv.hpp"

class ImagePublisherNode : public rclcpp::Node
{
public:
  ImagePublisherNode()
  : Node("image_publisher")
  {
    // 创建 publisher
    publisher_ = this->create_publisher<sensor_msgs::msg::Image>("camera/image_raw", 10);

    // 定时器：每 100ms 发布一次
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(100),
      std::bind(&ImagePublisherNode::timer_callback, this));

    // 载入图片
    image_ = cv::Mat(480, 640, CV_8UC3, cv::Scalar(255, 0, 0));
    if (image_.empty()) {
      RCLCPP_ERROR(this->get_logger(), "无法加载 test.jpg");
    }
  }

private:
  void timer_callback()
  {
    if (image_.empty()) return;

    // 使用 cv_bridge 转换 OpenCV 图像到 ROS2 消息
    std_msgs::msg::Header header;
    header.stamp = this->now();
    header.frame_id = "camera_frame";

    sensor_msgs::msg::Image::SharedPtr msg =
      cv_bridge::CvImage(header, "bgr8", image_).toImageMsg();

    publisher_->publish(*msg);
    RCLCPP_INFO(this->get_logger(), "发布了一帧图像");
  }

  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
  cv::Mat image_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ImagePublisherNode>());
  rclcpp::shutdown();
  return 0;
}
