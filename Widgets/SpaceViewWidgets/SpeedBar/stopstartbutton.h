#ifndef STOPSTARTBUTTON_H
#define STOPSTARTBUTTON_H

#include <QPushButton>

class StopStartButton : public QPushButton {
    Q_OBJECT

    enum class State { Off = 0, On };
public:
    explicit StopStartButton(QWidget* parent = nullptr);

signals:
    void stopButtonClicked();
    void startButtonClicked();

public slots:
    void stopButton();
    void startButton();

private slots:
    void changeState();

private:
    State m_eState;
};

#endif // STOPSTARTBUTTON_H
