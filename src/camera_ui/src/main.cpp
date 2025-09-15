#include <QApplication>
#include "camera_ui/main_window.hpp"
#include "camera_ui/camera_node.hpp"
#include <rclcpp/rclcpp.hpp>

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    QApplication app(argc, argv);

    auto camera_node = std::make_shared<CameraNode>();
    std::thread ros_spin_thread([&]() {
        rclcpp::spin(camera_node);
    });

    MainWindow window;
    window.show();

    int ret = app.exec();
    rclcpp::shutdown();
    if (ros_spin_thread.joinable()) {
        ros_spin_thread.join();
    }
    return ret;
}