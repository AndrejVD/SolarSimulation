#ifndef SIMULATIONINTERFACE_H
#define SIMULATIONINTERFACE_H

#include <QEvent>
#include <QWidget>

class AViewInterface;
class SpaceScene;

class SimulationInterface : public QWidget {
    Q_OBJECT

    enum class VisibilityStatus { Visible = 0, Hidden };

public:
    explicit SimulationInterface(QWidget* parent = nullptr);
    ~SimulationInterface() = default;

    void setScene(SpaceScene*);

    bool eventFilter(QObject *object, QEvent *event) override;
    void resizeEvent(QResizeEvent*) override;

public slots:
    void changeStatus();
    void changeVisibilityStatus(bool);

    void setHideItem(bool value = true);
    void setShowItem(bool value = true);

    void resizeInterface(QResizeEvent*);

    void calculateMask();

signals:
    void hideItem(bool);
    void showItem(bool);

private:
    VisibilityStatus m_eStatus;

private:
    void setHideItemPrivate(bool value);
};

#endif // SIMULATIONINTERFACE_H
