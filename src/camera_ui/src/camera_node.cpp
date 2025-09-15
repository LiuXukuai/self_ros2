#include "camera_ui/camera_node.hpp"

CameraNode::CameraNode(QObject *parent) : QObject(parent), rclcpp::Node("camera_node")
{
    pub_ = this->create_publisher<sensor_msgs::msg::Image>("camera/image", 10);
    service_ = this->create_service<camera_interface::srv::SetCameraParams>(
        "set_camera_params",
        std::bind(&CameraNode::setParamsCallback, this, std::placeholders::_1, std::placeholders::_2)
    );
}
//auto client = camera_node_->create_client<camera_interface::srv::SetCameraParams>("set_camera_params");

CameraNode::~CameraNode()
{
    stop();
}

void CameraNode::start()
{
    auto callback = [this]() -> void {

        cv::Mat frame(height_, width_, CV_8UC3, cv::Scalar(0, 255, 0));

        auto msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", frame).toImageMsg();
        pub_->publish(*msg);

        printf("%s test\n", __func__);
        
        QImage qimg(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
        emit frameReady(qimg.rgbSwapped());
    };

    timer_ = this->create_wall_timer(std::chrono::milliseconds(33), callback);
}

void CameraNode::stop()
{
    timer_.reset();
}

void CameraNode::setParamsCallback(
    const std::shared_ptr<camera_interface::srv::SetCameraParams::Request> request,
    std::shared_ptr<camera_interface::srv::SetCameraParams::Response> response
)
{
    width_ = request->width;
    height_ = request->height;
    exposure_ = request->exposure;

    response->success = true;
    response->message = "Parameters updated";

    RCLCPP_INFO(this->get_logger(), "Updated params %dx%d exposure=%d",
    width_, height_, exposure_);
}