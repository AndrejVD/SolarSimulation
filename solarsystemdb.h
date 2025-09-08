#ifndef SOLARSYSTEMDB_H
#define SOLARSYSTEMDB_H

#include<QtSql>
#include "constants.h"

class SolarSystemDB {
public:
    SolarSystemDB();
    ~SolarSystemDB();

    QString getInfo(SpaceObjectsType, const QString&);

    QStringList getPlanetsName();
    QStringList getAsderoidsName();
    QStringList getNaturalSatellites(const QString&) const;

    QMap<QString, qreal> getElements(const QString&);
    QMap<QString, QString> getRocket(const QString&);
    QStringList getRocketNames();

    void show_tables() const;

private:
    QSqlDatabase m_db;

    QString getRocketInfo(const QString&);
    QString getPlanetInfo(const QString&);
};

#endif // SOLARSYSTEMDB_H
