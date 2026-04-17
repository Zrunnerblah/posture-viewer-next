#include <QDebug>
#include "PatientDataManager.h"

#include <QDir>
#include <QStandardPaths>

PatientDataManager::PatientDataManager()
{
}

QString PatientDataManager::getBaseDataPath()
{
    QString documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);

    QString path = documents + "/PostureViewerNewData/Patients";

    qDebug() << "Patient data path:" << path;

    QDir().mkpath(path);

    return path;
}

bool PatientDataManager::createPatient(const QString& patientName)
{
    QString path = getBaseDataPath() + "/" + patientName;

    return QDir().mkpath(path);
}

bool PatientDataManager::createSession(const QString& patientName, const QString& date)
{
    QString path = getBaseDataPath() + "/" + patientName + "/" + date;

    return QDir().mkpath(path);
}

QStringList PatientDataManager::getPatients()
{
    QDir dir(getBaseDataPath());

    return dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
}

QStringList PatientDataManager::getSessions(const QString& patientName)
{
    QDir dir(getBaseDataPath() + "/" + patientName);

    return dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
}

QString PatientDataManager::getSessionPath(const QString& patientName, const QString& date)
{
    return getBaseDataPath() + "/" + patientName + "/" + date;
}