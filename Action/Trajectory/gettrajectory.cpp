#include "gettrajectory.h"

#include "Action/Trajectory/biellipticaltransfer.h"
#include "Action/Trajectory/hohmanntransfer.h"

std::unique_ptr<AbstractTrajectoryAction>
getTrajectory(const QMap<QString, QString> &flighInfoMap, SpaceScene* scene) {
    if (flighInfoMap["Method"] == "Bi-Elliptic Transfer")
        return std::make_unique<BiEllipticalTransfer>(flighInfoMap, scene);

    else
        return std::make_unique<HohmannTransfer>(flighInfoMap, scene);
}
