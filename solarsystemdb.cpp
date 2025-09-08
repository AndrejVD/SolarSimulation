#include "solarsystemdb.h"

#include <QSqlQuery>

// opens the database
SolarSystemDB::SolarSystemDB()
    : m_db(QSqlDatabase::addDatabase("QSQLITE")) {

    m_db.setDatabaseName("SolarSystem.db");

    if (!m_db.open()) {
        qDebug() << "Cannot open database:" << m_db.lastError();
    }
}

// closes the database
SolarSystemDB::~SolarSystemDB() {
    m_db.close();
    m_db = QSqlDatabase();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}


// get the orbital elements from the database
QMap<QString, qreal> SolarSystemDB::getElements(const QString& name) {
    QMap<QString, qreal> map;

    // query
    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT * FROM OrbitElements WHERE name = :name;");
    databaseQuery.bindValue(":name", name);
    if (!databaseQuery.exec()) {
        qDebug() << "get_elements query Error! : " << databaseQuery.lastError();
        return map;
    }

    if(databaseQuery.next()) {
        QSqlRecord rec = databaseQuery.record();
        map["e"]     = databaseQuery.value(rec.indexOf("e")).toDouble();
        map["q"]     = databaseQuery.value(rec.indexOf("q")).toDouble();
        map["i"]     = databaseQuery.value(rec.indexOf("i")).toDouble();
        map["omega"] = databaseQuery.value(rec.indexOf("omega")).toDouble();
        map["w"]     = databaseQuery.value(rec.indexOf("w")).toDouble();
        map["Tp_jd"] = databaseQuery.value(rec.indexOf("Tp_jd")).toDouble();
        map["n"]     = databaseQuery.value(rec.indexOf("n")).toDouble();
        map["M"]     = databaseQuery.value(rec.indexOf("M")).toDouble();
        map["nu"]    = databaseQuery.value(rec.indexOf("nu")).toDouble();
        map["a"]     = databaseQuery.value(rec.indexOf("a")).toDouble();
        map["dist"]  = databaseQuery.value(rec.indexOf("dist")).toDouble();
        map["p"]     = databaseQuery.value(rec.indexOf("p")).toDouble();
    }

    return map;
}

// get data planets information from the database
QString SolarSystemDB::getInfo(SpaceObjectsType obj, const QString& name) {
    if(obj == SpaceObjectsType::Rocket)
        return getRocketInfo(name);

    return getPlanetInfo(name);
}

QStringList SolarSystemDB::getPlanetsName() {
    QStringList list;

    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT name FROM info;");
    if (!databaseQuery.exec()) {
        qDebug() << "getPlanetsName query Error! : " << databaseQuery.lastError();
        return list;
    }

    while( databaseQuery.next() ) {
        QSqlRecord rec = databaseQuery.record();
        list << databaseQuery.value(rec.indexOf("name")).toString();
    }

    return list;
}


// get asteroids names
QStringList SolarSystemDB::getAsderoidsName() {
    QStringList list;

    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT * FROM Asteroids;");
    if (!databaseQuery.exec()) {
        qDebug() << "get_asderoidsName query Error! : " << databaseQuery.lastError();
        return list;
    }

    while(databaseQuery.next()) {
        QSqlRecord rec = databaseQuery.record();
        list << databaseQuery.value(rec.indexOf("name")).toString();
    }

    return list;
}


// show all created tables, only to check database contents
void SolarSystemDB::show_tables() const {
    QStringList l = m_db.tables();
    for (const auto& str : l)
        qDebug() << "Tables : " << str;
}

QString SolarSystemDB::getRocketInfo(const QString& name) {
    QMap<QString, QString> map = getRocket(name);

    QString str = "Dimensions : \n    "
                  "Height : %1 m\n    "
                  "Diameter : %2 m\n "
                  "Mass : %3\n    "
                  "Gross mass : %4 t\n    "
                  "Propellant mass :  %5 t\n"
                  "Characteristics : \n     "
                  "Maximum thrust : %6 N\n    "
                  "Specific Impulse : %7s";

    return str.arg(map["height"]
                   , map["diameter"]
                   , map["empty_mass"]
                   , map["gross_mass"]
                   , map["propellant_mass"]
                   , map["maximum_thrust"]
                   , map["specific_impulse"]);
}

QString SolarSystemDB::getPlanetInfo(const QString& name) {
    QString info = "";
    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT * FROM info WHERE name = :name;");
    databaseQuery.bindValue(":name", name);
    if (!databaseQuery.exec()) {
        qDebug() << "get_info query Error! : " << databaseQuery.lastError();
        return info;
    }

    if ( databaseQuery.next() ) {
        QSqlRecord rec = databaseQuery.record();

        QString info = "Name : %1\n"
                       "Type : %2\n"
                       "Mass : %3e+24 kg\n"
                       "Radius : %4e+03 km\n"
                       "Density : %5 kg/m^3\n"
                       "Gravity : %6 m/s^2\n"
                       "Escape Velocity : %7 km/s\n"
                       "Magnetic Field : %8\n"
                       "Orbital Period : %9 d\n"
                       "Day Length : %10 h\n"
                       "Moons : %11\n"
                       "Mean T : %12C\n"
                       "Rings : %13\n";


        return info.arg(databaseQuery.value(rec.indexOf("name")).toString()
                        , databaseQuery.value(rec.indexOf("type")).toString()
                        , databaseQuery.value(rec.indexOf("mass")).toString()
                        , databaseQuery.value(rec.indexOf("radius")).toString()
                        , QString::number(databaseQuery.value(rec.indexOf("density")).toDouble(), 'g', 2)
                        , QString::number(databaseQuery.value(rec.indexOf("gravity")).toDouble(), 'g', 2)
                        , QString::number(databaseQuery.value(rec.indexOf("escapeV")).toDouble(), 'g', 2)
                        , databaseQuery.value(rec.indexOf("magneticField")).toString()
                        , QString::number(databaseQuery.value(rec.indexOf("orbitalPeriod")).toDouble(), 'g', 2)
                        , databaseQuery.value(rec.indexOf("dayLength")).toString()
                        , databaseQuery.value(rec.indexOf("nMoons")).toString()
                        , QString::number(databaseQuery.value(rec.indexOf("meanT")).toDouble(), 'g', 2)
                        , databaseQuery.value(rec.indexOf("ringS")).toString());
    }

    return info;
}


// get list of names of all natural satelites of the given planet
QStringList SolarSystemDB::getNaturalSatellites(const QString& name) const {
    QStringList list;

    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT name FROM NaturalSatellites WHERE planet = :name;");
    databaseQuery.bindValue(":name", name);
    if (!databaseQuery.exec()) {
        qDebug() << "getNaturalSatellites query Error! : " << databaseQuery.lastError();
        return list;
    }


    while(databaseQuery.next()) {
        QSqlRecord rec = databaseQuery.record();
        list << databaseQuery.value(rec.indexOf("name")).toString();
    }

    return list;
}

// get rocket data
QMap<QString, QString> SolarSystemDB::getRocket(const QString &name) {
    QMap<QString, QString> map;

    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT * FROM Rockets WHERE name = :name;");
    databaseQuery.bindValue(":name", name);
    if (!databaseQuery.exec()) {
        qDebug() << "getRocket query Error! : " << databaseQuery.lastError();
        return map;
    }

    if(databaseQuery.next()) {
        QSqlRecord rec = databaseQuery.record();

        map["Name"]             = name;
        map["height"]           = databaseQuery.value(rec.indexOf("height")).toString();
        map["diameter"]         = databaseQuery.value(rec.indexOf("diameter")).toString();
        map["empty_mass"]       = databaseQuery.value(rec.indexOf("empty_mass")).toString();
        map["gross_mass"]       = databaseQuery.value(rec.indexOf("gross_mass")).toString();
        map["propellant_mass"]  = databaseQuery.value(rec.indexOf("propellant_mass")).toString();
        map["maximum_thrust"]   = databaseQuery.value(rec.indexOf("maximum_thrust")).toString();
        map["specific_impulse"] = databaseQuery.value(rec.indexOf("specific_impulse")).toString();
    }

    return map;
}

// get rocket names
QStringList SolarSystemDB::getRocketNames() {
    QStringList list;

    QSqlQuery databaseQuery;
    databaseQuery.prepare("SELECT * FROM Rockets;");
    if (!databaseQuery.exec()) {
        qDebug() << "getRocketNames query Error! : " << databaseQuery.lastError();
        return list;
    }

    while(databaseQuery.next()) {
        QSqlRecord rec = databaseQuery.record();
        list << databaseQuery.value(rec.indexOf("name")).toString();
    }

    return list;
}






