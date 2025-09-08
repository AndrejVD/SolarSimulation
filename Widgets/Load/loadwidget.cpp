#include "loadwidget.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QPushButton>

#include "throbber.h"

LoadWidget::LoadWidget(QWidget *parent)
    : QWidget{parent, Qt::CustomizeWindowHint | Qt::FramelessWindowHint}
    , m_steText("App Is Loading")
    , m_pBar(new Throbber)
    , m_pLabel(new QLabel(m_steText))
    , m_pTimer(new QTimer(this))
    , m_nTimerTime(10){

    m_pLabel->setAlignment(Qt::AlignCenter);
    setFixedSize(300, 300);

    QPushButton* btn = new QPushButton("X", this);
    btn->setFlat(true);
    connect(btn, &QPushButton::clicked, [](){ exit(0); });
    btn->setFixedSize(20, 20);
    btn->move(width() - 25, 5);

    QVBoxLayout* lay = new QVBoxLayout(this);
    lay->setAlignment(Qt::AlignCenter);
    lay->addWidget(m_pBar);
    lay->addWidget(m_pLabel);

    connect(m_pTimer, &QTimer::timeout, this, &LoadWidget::increases);
}


void LoadWidget::increases() {
    int val = m_pBar->value();

    if(val < 120)
        m_pLabel->setText(m_steText + ".");
    else if(val < 240)
        m_pLabel->setText(m_steText + "..");
    else
        m_pLabel->setText(m_steText + "...");


    m_pBar->increase();
}

void LoadWidget::startTimer(){
    m_pTimer->start(m_nTimerTime);
}

void LoadWidget::stopTaimer() {
    m_pTimer->stop();
}

void LoadWidget::setText(const QString &newText) {
    m_steText = newText;
}

void LoadWidget::hideEvent(QHideEvent *event) {
    m_pTimer->stop();

    QWidget::hideEvent(event);
}

void LoadWidget::showEvent(QShowEvent *event) {
    m_pTimer->start(m_nTimerTime);

    QWidget::showEvent(event);
}

void LoadWidget::setTimerTime(int newTime) {
    m_nTimerTime = newTime;
}
