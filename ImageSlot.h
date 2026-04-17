#ifndef IMAGESLOT_H
#define IMAGESLOT_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QMouseEvent>

#include "GridImageLabel.h"

class ImageSlot : public QWidget
{
    Q_OBJECT

public:
    explicit ImageSlot(const QString& title, QWidget* parent = nullptr);

    void setImage(const QPixmap &pixmap);
    void setGridSpacing(int spacing);
    void setGridVisible(bool visible);
    void setGridBrightness(int value);
    void setGridColor(int value);
signals:
    void captureRequested(ImageSlot* slot);

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    QLabel* titleLabel;
    GridImageLabel* imageLabel;
    GridImageLabel* getImageLabel() const;
    GridImageLabel* gridLabel;
};

#endif