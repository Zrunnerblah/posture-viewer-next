#include "ImageSlot.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include <QPixmap>
#include <QVBoxLayout>
#include "GridImageLabel.h"

ImageSlot::ImageSlot(const QString& title, QWidget* parent)
    : QWidget(parent)
{
    titleLabel = new QLabel(title);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-weight: bold;");

    imageLabel = new GridImageLabel;
    imageLabel->setMinimumSize(500, 800);
    imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    imageLabel->setStyleSheet("background-color: #eeeeee;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(titleLabel);
    layout->addWidget(imageLabel);
}

GridImageLabel* ImageSlot::getImageLabel() const
{
    return imageLabel;
}

void ImageSlot::setImage(const QPixmap& pixmap)
{
    imageLabel->setPixmap(
        pixmap.scaled(
            imageLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}
void ImageSlot::setGridSpacing(int spacing)
{
    imageLabel->setGridSpacing(spacing);
}

void ImageSlot::setGridVisible(bool visible)
{
    imageLabel->setGridVisible(visible);
}

void ImageSlot::setGridBrightness(int value)
{
    imageLabel->setGridBrightness(value);
}

void ImageSlot::setGridColor(int value)
{
    if (!imageLabel)
        return;

    imageLabel->setGridColor(value);
}

void ImageSlot::mousePressEvent(QMouseEvent* event)
{
    emit captureRequested(this);
    QWidget::mousePressEvent(event);
}