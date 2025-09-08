#ifndef SETTINGS_H
#define SETTINGS_H

#include "constants.h"
#include <QDateTime>
#include <QPointF>

class Settings : public QObject {
    Q_OBJECT

public:
    OrbitShape Shape = OrbitShape::Elleptical;
    OrbitOrientation Orientation = OrbitOrientation::Normal;
    qreal currentDateJul = QDateTime::currentDateTime().date().toJulianDay();
    const QPointF UniverseCenter = QPointF(70000, 100000);

    Settings() = default;
    ~Settings() = default;

signals:
    void shapeChanged();
    void orientationChanged();
};

#endif // SETTINGS_H
