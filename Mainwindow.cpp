#include <QScrollArea>
#include "MainWindow.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QLabel>
#include "PatientDataManager.h"
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    PatientDataManager dataManager;

    dataManager.createPatient("Test_Patient");
    dataManager.createSession("Test_Patient", "2026-03-04");

    loadSession("Test_Patient", "2026-03-04");

    QStringList patients = dataManager.getPatients();

    qDebug() << "Patients found:";

    for (const QString& patient : patients)
    {
        qDebug() << " -" << patient;

        QStringList sessions = dataManager.getSessions(patient);

        qDebug() << " Sessions:";

        for (const QString& session : sessions)
        {
            qDebug() << "   " << session;
        }
    }

    setWindowTitle("Posture Viewer Next");

    QWidget* central = new QWidget;
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    QVBoxLayout* leftLayout = new QVBoxLayout;

    QHBoxLayout* selectorLayout = new QHBoxLayout;

    QLabel* patientLabel = new QLabel("Patient:");
    QLabel* sessionLabel = new QLabel("Session:");
    QLabel* compareLabel = new QLabel("Compare:");

    patientSelector = new QComboBox;
    sessionSelector = new QComboBox;
    compareSelector = new QComboBox;

    connect(patientSelector, &QComboBox::currentTextChanged,
        this, &MainWindow::onPatientChanged);

    connect(sessionSelector, &QComboBox::currentTextChanged,
        this, &MainWindow::onSessionChanged);

    connect(compareSelector, &QComboBox::currentTextChanged,
        this, &MainWindow::onCompareSessionChanged);

    preTimelineLabel = new QLabel("Pre Timeline:");
    postTimelineLabel = new QLabel("Post Timeline:");

    preTimelineSlider = new QSlider(Qt::Horizontal);
    postTimelineSlider = new QSlider(Qt::Horizontal);

    syncCheckBox = new QCheckBox("Sync Sessions");
    syncCheckBox->setChecked(true);

    selectorLayout->addWidget(patientLabel);
    selectorLayout->addWidget(patientSelector);
    selectorLayout->addWidget(sessionLabel);
    selectorLayout->addWidget(sessionSelector);
    selectorLayout->addWidget(compareLabel);
    selectorLayout->addWidget(compareSelector);
    selectorLayout->addWidget(preTimelineLabel);
    selectorLayout->addWidget(preTimelineSlider);
    selectorLayout->addWidget(postTimelineLabel);
    selectorLayout->addWidget(postTimelineSlider);
    selectorLayout->addWidget(syncCheckBox);

    leftLayout->addLayout(selectorLayout);

    connect(preTimelineSlider, &QSlider::valueChanged,
        this, &MainWindow::onPreTimelineChanged);

    connect(postTimelineSlider, &QSlider::valueChanged,
        this, &MainWindow::onPostTimelineChanged);

    gridBrightnessSlider = new QSlider(Qt::Horizontal);

    gridBrightnessSlider->setRange(0, 255);
    gridBrightnessSlider->setValue(120); // nice default

    qDebug() << "Slider pointer:" << gridBrightnessSlider;

    connect(gridBrightnessSlider, &QSlider::valueChanged,
        this, &MainWindow::onGridBrightnessChanged);

    // ===== 3x2 GRID =====

    QGridLayout* gridLayout = new QGridLayout;

    preFront = new ImageSlot("Pre - Front");
    preSide = new ImageSlot("Pre - Side");
    preBack = new ImageSlot("Pre - Back");

    postFront = new ImageSlot("Post - Front");
    postSide = new ImageSlot("Post - Side");
    postBack = new ImageSlot("Post - Back");

    imageSlots.clear();

    imageSlots.push_back(preFront);
    imageSlots.push_back(preSide);
    imageSlots.push_back(preBack);
    imageSlots.push_back(postFront);
    imageSlots.push_back(postSide);
    imageSlots.push_back(postBack);

    for (auto slot : imageSlots)
    {
        connect(slot, &ImageSlot::clicked,
            this, &MainWindow::onImageSlotClicked);
    }

    onGridBrightnessChanged(gridBrightnessSlider->value());

    int initialBrightness = 120;

    gridLayout->addWidget(preFront, 0, 0);
    gridLayout->addWidget(postFront, 0, 1);

    gridLayout->addWidget(preSide, 1, 0);
    gridLayout->addWidget(postSide, 1, 1);

    gridLayout->addWidget(preBack, 2, 0);
    gridLayout->addWidget(postBack, 2, 1);

    // ===== CONTROL PANEL =====

    QWidget* controlPanel = new QWidget;
    QVBoxLayout* controlLayout = new QVBoxLayout(controlPanel);

    QLabel* brightnessLabel = new QLabel("Grid Brightness");

    gridBrightnessSlider = new QSlider(Qt::Vertical);
    gridBrightnessSlider->setRange(0, 255);
    gridBrightnessSlider->setValue(128);

    gridToggle = new QCheckBox("Show Grid");
    gridToggle->setChecked(true);

    QLabel* sliderLabel = new QLabel("Grid Spacing");

    gridSlider = new QSlider(Qt::Vertical);
    gridSlider->setRange(20, 200);
    gridSlider->setValue(60);

    controlLayout->addWidget(sliderLabel);
    controlLayout->addWidget(gridSlider);

    controlLayout->addSpacing(15);

    controlLayout->addWidget(gridToggle);

    controlLayout->addSpacing(15);

    controlLayout->addWidget(brightnessLabel);
    controlLayout->addWidget(gridBrightnessSlider);

    controlLayout->addStretch();

    connect(gridSlider,
        QOverload<int>::of(&QSlider::valueChanged),
        this,
        &MainWindow::applyGridSpacing);

    connect(gridToggle, &QCheckBox::toggled,
        this, &MainWindow::applyGridVisibility);

    connect(gridBrightnessSlider,
        QOverload<int>::of(&QSlider::valueChanged),
        this,
        &MainWindow::onGridBrightnessChanged);

    QLabel* gridColorLabel = new QLabel("Grid Color");

    controlLayout->addSpacing(15);

    QSlider* gridColorSlider = new QSlider(Qt::Vertical);

    connect(gridColorSlider, &QSlider::valueChanged,
        this, &MainWindow::onGridColorChanged);

    controlLayout->addWidget(gridColorLabel);
    controlLayout->addWidget(gridColorSlider);

    gridColorSlider->setRange(0, 255);   // 0 = black, 255 = white
    gridColorSlider->setValue(0);        // start black

    // ===== SCROLL AREA =====

    QScrollArea* scrollArea = new QScrollArea;
    QWidget* gridContainer = new QWidget;

    gridContainer->setLayout(gridLayout);

    scrollArea->setWidget(gridContainer);
    scrollArea->setWidgetResizable(true);

    leftLayout->addWidget(scrollArea);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addWidget(controlPanel);

    setCentralWidget(central);

    resize(1500, 1000);

    patientSelector->addItems(patients);

    if (!patients.isEmpty())
    {
        QStringList sessions = dataManager.getSessions(patients.first());
        sessionSelector->addItems(sessions);
        compareSelector->addItems(sessions);
    }

    loadTestImages();
}

void MainWindow::applyGridSpacing(int value)
{
    preFront->setGridSpacing(value);
    preSide->setGridSpacing(value);
    preBack->setGridSpacing(value);

    postFront->setGridSpacing(value);
    postSide->setGridSpacing(value);
    postBack->setGridSpacing(value);
}

void MainWindow::applyGridVisibility(bool visible)
{
    preFront->setGridVisible(visible);
    preSide->setGridVisible(visible);
    preBack->setGridVisible(visible);

    postFront->setGridVisible(visible);
    postSide->setGridVisible(visible);
    postBack->setGridVisible(visible);
}

void MainWindow::loadTestImages()
{
    QString file = QFileDialog::getOpenFileName(this, "Select Test Image");

    if (!file.isEmpty())
    {
        QPixmap pix(file);

        preFront->setImage(pix);
        preSide->setImage(pix);
        preBack->setImage(pix);

        postFront->setImage(pix);
        postSide->setImage(pix);
        postBack->setImage(pix);
    }
}

void MainWindow::loadSession(QString patient, QString session)
{
    PatientDataManager dataManager;

    QString path = dataManager.getSessionPath(patient, session);

    QPixmap preFrontPix(path + "/pre_front.jpg");
    QPixmap preSidePix(path + "/pre_side.jpg");
    QPixmap preBackPix(path + "/pre_back.jpg");

    QPixmap postFrontPix(path + "/post_front.jpg");
    QPixmap postSidePix(path + "/post_side.jpg");
    QPixmap postBackPix(path + "/post_back.jpg");

    if (!preFrontPix.isNull()) preFront->setImage(preFrontPix);
    if (!preSidePix.isNull()) preSide->setImage(preSidePix);
    if (!preBackPix.isNull()) preBack->setImage(preBackPix);

    if (!postFrontPix.isNull()) postFront->setImage(postFrontPix);
    if (!postSidePix.isNull()) postSide->setImage(postSidePix);
    if (!postBackPix.isNull()) postBack->setImage(postBackPix);
}

void MainWindow::onPatientChanged(const QString& patient)
{
    PatientDataManager dataManager;

    sessionSelector->clear();

    QStringList sessions = dataManager.getSessions(patient);
    sessionSelector->addItems(sessions);

    if (!sessions.isEmpty())
    {
        loadSession(patient, sessions.first());
    }
    currentSessions = sessions;

    int maxIndex = currentSessions.size() - 1;

    preTimelineSlider->setMaximum(maxIndex);
    postTimelineSlider->setMaximum(maxIndex);
}

void MainWindow::onSessionChanged(const QString& session)
{
    QString patient = patientSelector->currentText();

    if (!patient.isEmpty() && !session.isEmpty())
    {
        loadSession(patient, session);
    }
}

void MainWindow::onCompareSessionChanged(const QString& session)
{
    QString patient = patientSelector->currentText();

    if (!patient.isEmpty() && !session.isEmpty())
    {
        PatientDataManager dataManager;

        QString path = dataManager.getSessionPath(patient, session);

        QPixmap front(path + "/pre_front.jpg");
        QPixmap side(path + "/pre_side.jpg");
        QPixmap back(path + "/pre_back.jpg");

        if (!front.isNull()) postFront->setImage(front);
        if (!side.isNull()) postSide->setImage(side);
        if (!back.isNull()) postBack->setImage(back);
    }
}

void MainWindow::onPreTimelineChanged(int index)
{
    if (index >= 0 && index < currentSessions.size())
    {
        QString patient = patientSelector->currentText();
        QString session = currentSessions[index];

        sessionSelector->setCurrentText(session);

        if (syncCheckBox->isChecked())
        {
            postTimelineSlider->setValue(index);
            compareSelector->setCurrentText(session);
        }
    }
}

void MainWindow::onPostTimelineChanged(int index)
{
    if (index >= 0 && index < currentSessions.size())
    {
        QString patient = patientSelector->currentText();
        QString session = currentSessions[index];

        compareSelector->setCurrentText(session);

        if (syncCheckBox->isChecked())
        {
            preTimelineSlider->setValue(index);
            sessionSelector->setCurrentText(session);
        }
    }
}

void MainWindow::onGridBrightnessChanged(int value)
{
    for (auto slot : imageSlots)
    {
        qDebug() << "Slot pointer:" << slot;
    }

    for (auto slot : imageSlots)
    {
        if (slot)
            slot->setGridBrightness(value);
    }
}

void MainWindow::onGridColorChanged(int value)
{
    for (auto slot : imageSlots)
    {
        if (slot)
            slot->setGridColor(value);
    }
}

void MainWindow::onImageSlotClicked(ImageSlot* slot)
{
    if (!slot) return;

    // TEMP TEST IMAGE (instead of camera)
    QImage frame("C:/temp/test.jpg");

    if (frame.isNull())
    {
        qDebug() << "Failed to load test image";
        return;
    }

    slot->setImage(QPixmap::fromImage(frame));
}

void MainWindow::onCaptureRequested(ImageSlot* slot)
{
    if (!cameraActive) return;

    QImage frame = getCurrentCameraFrame(); // You will implement this

    QPixmap pix = QPixmap::fromImage(frame);

    QString patient = patientSelector->currentText();
    QString session = sessionSelector->currentText();

    if (patient.isEmpty() || session.isEmpty())
        return;

    PatientDataManager dataManager;
    QString path = dataManager.getSessionPath(patient, session);

    QString filePath;

    if (slot == preFront)
        filePath = path + "/pre_front.jpg";
    else if (slot == postFront)
        filePath = path + "/post_front.jpg";
    else if (slot == preSide)
        filePath = path + "/pre_side.jpg";
    else if (slot == postSide)
        filePath = path + "/post_side.jpg";
    else if (slot == preBack)
        filePath = path + "/pre_back.jpg";
    else if (slot == postBack)
        filePath = path + "/post_back.jpg";

    pix.save(filePath);
    slot->setImage(pix);
}