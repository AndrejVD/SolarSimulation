#include "stopstartbutton.h"

#include <QCommonStyle>

StopStartButton::StopStartButton(QWidget* parent)
    :  QPushButton(parent)
    ,  m_eState(State::Off) {

    QCommonStyle styleBtn;
    setIcon(styleBtn.standardIcon(QStyle::SP_MediaPlay));
    connect(this, &QPushButton::pressed, this, &StopStartButton::changeState);
    setShortcut(QKeySequence(Qt::Key_P));
}

// change style of the button when simulation started
void StopStartButton::changeState() {
    if (m_eState != State::On) {
        startButton();
        emit startButtonClicked();
    } else {
        stopButton();
        emit stopButtonClicked();
    }
}

// change style of the button when simulation finished
void StopStartButton::stopButton(){
    QCommonStyle styleBtn;

    setIcon(styleBtn.standardIcon(QStyle::SP_MediaPlay));
    m_eState = State::Off;
}

void StopStartButton::startButton() {
    QCommonStyle styleBtn;

    setIcon(styleBtn.standardIcon(QStyle::SP_MediaPause));
    m_eState = State::On;
}

