#include "GridImageLabel.h"

GridImageLabel::GridImageLabel(QWidget* parent)
    : QLabel(parent),
    m_gridSpacing(60),
    m_gridVisible(true),
    m_gridColor(0)
{
    setAlignment(Qt::AlignCenter);
}

void GridImageLabel::setGridSpacing(int spacing)
{
    m_gridSpacing = spacing;
    update();
}

void GridImageLabel::setGridVisible(bool visible)
{
    m_gridVisible = visible;
    update();
}

void GridImageLabel::setPixmap(const QPixmap& pixmap)
{
    m_originalPixmap = pixmap;

    QLabel::setPixmap(
        pixmap.scaled(
            size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
}

void GridImageLabel::resizeEvent(QResizeEvent* event)
{
    if (!m_originalPixmap.isNull())
    {
        QLabel::setPixmap(
            m_originalPixmap.scaled(
                size(),
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation));
    }

    QLabel::resizeEvent(event);
}

void GridImageLabel::paintEvent(QPaintEvent* event)
{
    QLabel::paintEvent(event);

    if (!m_gridVisible || m_gridSpacing <= 0)
        return;

    QPainter painter(this);

    QColor gridColor(m_gridColor, m_gridColor, m_gridColor, m_gridBrightness);

    QPen pen(gridColor);
    pen.setWidth(1);
    painter.setPen(pen);

    int w = width();
    int h = height();

    int majorStep = 5; // every 5 lines is thicker

    // Vertical lines
    int count = 0;
    for (int x = 0; x < w; x += m_gridSpacing, count++)
    {
        if (count % majorStep == 0)
            pen.setWidth(2);  // major line
        else
            pen.setWidth(1);  // minor line

        painter.setPen(pen);
        painter.drawLine(x, 0, x, h);
    }

    // Horizontal lines
    count = 0;
    for (int y = 0; y < h; y += m_gridSpacing, count++)
    {
        if (count % majorStep == 0)
            pen.setWidth(2);
        else
            pen.setWidth(1);

        painter.setPen(pen);
        painter.drawLine(0, y, w, y);
    }
}
void GridImageLabel::setGridBrightness(int value)
{
    m_gridBrightness = value;
    update(); // repaint
}
void GridImageLabel::setGridColor(int value)
{
    m_gridColor = value;
    update();
}