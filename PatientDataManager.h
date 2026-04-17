#ifndef PATIENTDATAMANAGER_H
#define PATIENTDATAMANAGER_H

#include <QString>
#include <QStringList>

class PatientDataManager
{
public:
    PatientDataManager();

    QString getBaseDataPath();

    bool createPatient(const QString& patientName);
    bool createSession(const QString& patientName, const QString& date);

    QStringList getPatients();
    QStringList getSessions(const QString& patientName);

    QString getSessionPath(const QString& patientName, const QString& date);
};

#endif#pragma once
