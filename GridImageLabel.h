#ifndef GRIDIMAGELABEL_H
#define GRIDIMAGELABEL_H

#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QResizeEvent>

class GridImageLabel : public QLabel
{
    Q_OBJECT

public:
    explicit GridImageLabel(QWidget* parent = nullptr);

    void setGridSpacing(int spacing);
    void setGridVisible(bool visible);
    void setGridColor(const QColor& color);
    void setGridBrightness(int value);
    void setPixmap(const QPixmap& pixmap);
    void setGridColor(int value);

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    int m_gridSpacing;
    bool m_gridVisible;
    int gridBrightness = 128;
    int m_gridColor = 0; // 0 = black

    QPixmap m_originalPixmap;
};

#endif