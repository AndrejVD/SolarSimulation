#ifndef SPEEDBARINTERFACE_H
#define SPEEDBARINTERFACE_H

#include "Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.h"

class SpaceScene;
class SimulateMotion;
class TimeLabel;

class SpeedBarInterface : public AViewInterface {
    Q_OBJECT
public:
    enum class Calendar { Off = 0, On };

    explicit SpeedBarInterface(QWidget *parent = nullptr, Calendar calendar = Calendar::On);
    ~SpeedBarInterface();

    void setScene(SpaceScene* scene) override;

public slots:
    void changeStartDate(qint64);
    void resetSpeedBar();

private:
    SimulateMotion* m_pSimulation;
    TimeLabel* m_pTimeLabel;
};

#endif // SPEEDBARINTERFACE_H
