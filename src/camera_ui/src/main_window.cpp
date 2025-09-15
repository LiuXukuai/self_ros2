#include "camera_ui/main_window.hpp"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);

    camera_selector_ = new QComboBox();
    camera_selector_->addItem("camera 0");
    resolution_selector_ = new QComboBox();
    resolution_selector_->addItem("640x480");
    resolution_selector_->addItem("1280x720");

    start_button_ = new QPushButton("start");
    stop_button_ = new QPushButton("stop");
    image_label_ = new QLabel();
    exposure_slider_ = new QSlider(Qt::Horizontal);
    exposure_slider_->setRange(1, 100);

    layout->addWidget(camera_selector_);
    layout->addWidget(resolution_selector_);
    layout->addWidget(start_button_);
    layout->addWidget(stop_button_);
    layout->addWidget(image_label_);
    layout->addWidget(exposure_slider_);

    setCentralWidget(central);

    camera_node_ = std::make_shared<CameraNode>();

    connect(start_button_, &QPushButton::clicked, this, &MainWindow::onStart);
    connect(stop_button_, &QPushButton::clicked, this, &MainWindow::onStop);
    connect(exposure_slider_, &QSlider::valueChanged, this, &MainWindow::onParamChange);
    connect(camera_node_.get(), &CameraNode::frameReady, this, &MainWindow::onNewFrame);

}

MainWindow::~MainWindow() {}

void MainWindow::onStart()
{
    camera_node_->start();
}
void MainWindow::onStop()
{
    camera_node_->stop();
}

void MainWindow::onNewFrame(const QImage &image)
{
    image_label_->setPixmap(QPixmap::fromImage(image).scaled(640, 480));
}

void MainWindow::onParamChange(int value)
{
    auto client = camera_node_->create_client<camera_interface::srv::SetCameraParams>("set_camera_params");
    while (!client->wait_for_service(std::chrono::seconds(1))) {}

    auto request = std::make_shared<camera_interface::srv::SetCameraParams::Request>();
    request->width = 640;
    request->height = 480;
    request->exposure = value;
    client->async_send_request(request);
}
