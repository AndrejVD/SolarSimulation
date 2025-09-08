#include "timelabel.h"

#include <QMouseEvent>

TimeLabel::TimeLabel(ShowDay showDayMode, CalendarStatus status)
    : QLabel()
    , m_eStatus(status)
    , m_eShowDay(showDayMode)
    , m_pCalendar(nullptr)
    , m_date(QDate::currentDate()){

    setFixedSize(75, 20);
    setAlignment(Qt::AlignCenter);

    if (m_eShowDay == ShowDay::Hide)
        setText(m_date.toString("MMM-yyyy"));
    else
        setText(m_date.toString("dd-MMM-yyyy"));
}

TimeLabel::~TimeLabel() {
    delete m_pCalendar;
}

// update time label
void TimeLabel::updateLabel() {
    if (m_eShowDay == ShowDay::Hide)
        setText(m_date.toString("MMM-yyyy"));
    else
        setText(m_date.toString("dd-MMM-yyyy"));
}

void TimeLabel::addDays(qint64 n) {
    m_date = m_date.addDays(n);
    updateLabel();
}

void TimeLabel::resetTime(qint64 julianDay) {
    m_date = QDate::fromJulianDay(julianDay);
    updateLabel();
}

void TimeLabel::deleteCalendar() {
    delete m_pCalendar;
    m_pCalendar = nullptr;
}

void TimeLabel::setCalendarBlocK(bool value) {
    m_eStatus = (value ? CalendarStatus::Off : CalendarStatus::On);
}

// display calendar than label pressed
void TimeLabel::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && m_eStatus == CalendarStatus::On) {
        m_pCalendar = new Calendar;
        connect(m_pCalendar, &Calendar::clicked,        this, &TimeLabel::dateChanged);
        connect(m_pCalendar, &Calendar::clicked,        this, &TimeLabel::setDate);
        connect(m_pCalendar, &Calendar::clicked,        this, &TimeLabel::updateLabel);
        connect(m_pCalendar, &Calendar::calendarClosed, this, &TimeLabel::deleteCalendar);

        m_pCalendar->setSelectedDate(m_date);
        m_pCalendar->show();
    }
}

void TimeLabel::setDate(const QDate &date) {
    m_date = date;
    updateLabel();
}

void TimeLabel::setDayTimeLabel(bool value) {
    m_eShowDay = (value ? ShowDay::Show : ShowDay::Hide);
    updateLabel();
}


