#ifndef ROCKETINFORMATIONWIDGET_H
#define ROCKETINFORMATIONWIDGET_H

#include <QLabel>

class RocketInformationWidget : public QLabel {
    Q_OBJECT
public:
    RocketInformationWidget(QVector<QString> _informationVector, int currentRocket, QWidget* pwtr = 0);

public slots:
    void updateInformation(int currentRocket);

private:
    QVector<QString> m_vecInformationVector;
};

#endif // ROCKETINFORMATIONWIDGET_H


