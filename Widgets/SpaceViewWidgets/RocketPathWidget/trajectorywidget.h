#ifndef TRAJECTORYWIDGET_H
#define TRAJECTORYWIDGET_H

#include <QDate>
#include <QWidget>

class TimeLabel;
class QComboBox;
class SpaceScene;

class FindTrajectoryWidget : public QWidget {
    Q_OBJECT
public:
    explicit FindTrajectoryWidget(QWidget *parent = nullptr);

    void setScene(SpaceScene*);

public slots:
    void openRocketDialog();
    void addAsteroids(bool);
    void findTrajectory();
    void setDate(const QDate&);

signals:
    void startButtonPressed(const QMap<QString, QString>&);
    void dateChanged(qint64);

private:
    QComboBox* m_boxStartPos;
    QComboBox* m_boxEndPos;
    QComboBox* m_boxMethod;
    QComboBox* m_boxRocketBox;
    TimeLabel* m_lblTimeLbl;
    QDate      m_currentDate;
};

#endif // TRAJECTORYWIDGET_H
