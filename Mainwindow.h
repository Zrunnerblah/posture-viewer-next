#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSlider>
#include <QCheckBox>
#include "ImageSlot.h"
#include <QComboBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    void loadSession(QString patient, QString session);
private:

    ImageSlot* preFront;
    ImageSlot* preSide;
    ImageSlot* preBack;

    ImageSlot* postFront;
    ImageSlot* postSide;
    ImageSlot* postBack;

    QSlider* gridSlider;
    QCheckBox* gridToggle;

    QStringList currentSessions;

    QSlider* preTimelineSlider;
    QSlider* postTimelineSlider;

    QLabel* preTimelineLabel;
    QLabel* postTimelineLabel;

    QCheckBox* syncCheckBox;

    QComboBox* patientSelector;
    QComboBox* sessionSelector;
    QComboBox* compareSelector;

    QSlider* gridBrightnessSlider;

    std::vector<ImageSlot*> imageSlots;
    QVBoxLayout* controlsLayout;

private slots:
    void onCaptureRequested(ImageSlot* slot);

private slots:
    void onPatientChanged(const QString& patient);
    void onSessionChanged(const QString& session);
    void onCompareSessionChanged(const QString& session);
    void onPreTimelineChanged(int index);
    void onPostTimelineChanged(int index);
    void onGridBrightnessChanged(int value);

    void loadTestImages();
    void applyGridSpacing(int value);
    void applyGridVisibility(bool visible);
    void onGridColorChanged(int value);
};

#endif
