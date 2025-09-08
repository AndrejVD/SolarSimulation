#ifndef STAR_H
#define STAR_H

#include "abstractspaceobject.h"

class Star : public AbstractSpaceObject {
        Q_OBJECT
public:
    Star(const QString&, const QColor&, const QPointF& _center);
    ~Star() override = default;

    // Virtual Interface
    void advance() override;
    QString getInfo() const override;
};

#endif // STAR_H
