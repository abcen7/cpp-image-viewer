#ifndef IMAGEVIEWER_H
#define IMAGEVIEWER_H

#include <QMainWindow>
#include <QLabel>
#include <QPixmap>

class ImageViewer : public QMainWindow {
    Q_OBJECT

public:
    explicit ImageViewer(QWidget *parent = nullptr);
    ~ImageViewer() = default;

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void openImage();
    void setAlignTopLeft();
    void setAlignCenter();

private:
    void updateImageDisplay();

    QLabel *imageLabel;
    QPixmap currentPixmap;
};

#endif // IMAGEVIEWER_H
