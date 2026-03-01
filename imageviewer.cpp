#include "imageviewer.h"
#include <QStandardPaths>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QResizeEvent>

ImageViewer::ImageViewer(QWidget *parent) : QMainWindow(parent) {
    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);

    imageLabel = new QLabel(this);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("background-color: #2b2b2b; border: 1px solid #555;");
    imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel->setMinimumSize(400, 300);

    auto *btnLayout = new QHBoxLayout();
    auto *btnOpen = new QPushButton("Открыть файл");
    auto *btnLeft = new QPushButton("В угол");
    auto *btnCenter = new QPushButton("В центр");

    btnLayout->addWidget(btnOpen);
    btnLayout->addWidget(btnLeft);
    btnLayout->addWidget(btnCenter);

    mainLayout->addWidget(imageLabel, 1);
    mainLayout->addLayout(btnLayout);
    setCentralWidget(centralWidget);

    connect(btnOpen, &QPushButton::clicked, this, &ImageViewer::openImage);
    connect(btnLeft, &QPushButton::clicked, this, &ImageViewer::setAlignTopLeft);
    connect(btnCenter, &QPushButton::clicked, this, &ImageViewer::setAlignCenter);

    setWindowTitle("Image Viewer");
    resize(1024, 768);
}

void ImageViewer::openImage() {
    QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);

    QString path = QFileDialog::getOpenFileName(
        this,
        "Выбрать фото",
        desktopPath,
        "Images (*.jpg *.jpeg *.bmp)"
        );

    if (!path.isEmpty()) {
        if (currentPixmap.load(path)) {
            updateImageDisplay();
        }
    }
}

void ImageViewer::updateImageDisplay() {
    if (!currentPixmap.isNull() && !imageLabel->size().isEmpty()) {
        imageLabel->setPixmap(currentPixmap.scaled(imageLabel->size(),
                                                   Qt::KeepAspectRatio,
                                                   Qt::SmoothTransformation));
    }
}

void ImageViewer::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event);
    updateImageDisplay();
}

void ImageViewer::setAlignTopLeft() {
    imageLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
}

void ImageViewer::setAlignCenter() {
    imageLabel->setAlignment(Qt::AlignCenter);
}
