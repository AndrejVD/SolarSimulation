#ifndef ROCKETPATH_H
#define ROCKETPATH_H

#include "Widgets/SpaceViewWidgets/AbstractInterface/aviewinterface.h"

class QListWidget;

class RocketPathInterface : public AViewInterface {
    Q_OBJECT
public:
    explicit RocketPathInterface(QWidget* pwtr = nullptr);

    void setScene(SpaceScene*) override;

public slots:
    void selectTrajectory(int);
    void setTrajectoryInformation(const QMap<QString, QString>& list);
    void resetInfo();

signals:
    void textChanged(const QString&);

private:
    QVector<QString> m_vecPath;
    QListWidget*     m_pPathListWidget;
};

#endif // ROCKETPATH_H
