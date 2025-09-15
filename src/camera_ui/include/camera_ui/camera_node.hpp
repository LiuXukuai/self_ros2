#pragma once
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <camera_interface/srv/set_camera_params.hpp>
#include <opencv2/opencv.hpp>
#include <QObject>
#include <QImage>

class CameraNode: public QObject, public rclcpp::Node
{
    Q_OBJECT
    public:
        using SharedPtr = std::shared_ptr<CameraNode>;
        explicit CameraNode(QObject *parent = nullptr);
        ~CameraNode();
        void start();
        void stop();
    signals:
        void frameReady(const QImage &image);
    private:
        void setParamsCallback(
            const std::shared_ptr<camera_interface::srv::SetCameraParams::Request> request,
            std::shared_ptr<camera_interface::srv::SetCameraParams::Response> response);
        
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pub_;
        rclcpp::Service<camera_interface::srv::SetCameraParams>::SharedPtr service_;
        rclcpp::TimerBase::SharedPtr timer_;

        int width_ = 640;
        int height_ = 480;
        int exposure_ = 50;
};