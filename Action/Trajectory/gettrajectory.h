#ifndef GETTRAJECTORY_H
#define GETTRAJECTORY_H

#include <memory>
#include "abstracttrajectoryaction.h"

std::unique_ptr<AbstractTrajectoryAction> getTrajectory(const QMap<QString, QString> &flighInfoMap, SpaceScene*);

#endif // GETTRAJECTORY_H
