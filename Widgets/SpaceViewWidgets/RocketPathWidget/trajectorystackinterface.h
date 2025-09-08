#ifndef TRAJECTORYSTACKINTERFACE_H
#define TRAJECTORYSTACKINTERFACE_H

#include "Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.h"

class SpaceScene;
class PathInformationWidget;
class FindTrajectoryWidget;
class QStackedWidget;
class AbstractTrajectoryAction;

class TrajectoryStackedInterface : public AViewInterface {
    Q_OBJECT

    using TrajectoryPtr = std::unique_ptr<AbstractTrajectoryAction>;

public:
    explicit TrajectoryStackedInterface(QWidget* parent = nullptr);
    ~TrajectoryStackedInterface() = default;

    void setScene(SpaceScene*) override;
    QSize resizeInterface(QResizeEvent* event) override;


signals:
    void startDateSelected(qint64);
    void flightStarted();
    void setInfo(const QMap<QString, QString>& list);
    void reset();

public slots:
    void switchToFlightWidget(const QMap<QString, QString>& flighInfoMap);
    void goBack();

private:
    FindTrajectoryWidget*  m_pTrajectoryWidget;
    PathInformationWidget* m_pPathInformation;
    QStackedWidget*        m_pStackedWidget;

    SpaceScene*            m_pScene;
    TrajectoryPtr          m_pTrajectory;
};

#endif // TRAJECTORYSTACKINTERFACE_H
