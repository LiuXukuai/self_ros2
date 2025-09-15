#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>
#include <QImage>
#include "camera_node.hpp"

class MainWindow : public QMainWindow
{
    Q_OBJECT
    public:
        MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

    private slots:
        void onStart();
        void onStop();
        void onNewFrame(const QImage &image);
        void onParamChange(int value);

    private:
        CameraNode::SharedPtr camera_node_;
        QComboBox *camera_selector_;
        QComboBox *resolution_selector_;
        QPushButton *start_button_;
        QPushButton *stop_button_;
        QLabel *image_label_;
        QSlider *exposure_slider_;
};