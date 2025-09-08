#ifndef TIMELABEL_H
#define TIMELABEL_H

#include <QDateTime>
#include <QLabel>

#include "calendar.h"

class TimeLabel : public QLabel {
    Q_OBJECT

public:
    enum class ShowDay { Hide = 0, Show };
    enum class CalendarStatus { Off = 0,  On };

    explicit TimeLabel(ShowDay showDayMode = ShowDay::Show, CalendarStatus status = CalendarStatus::On);
    ~TimeLabel();

    virtual void mousePressEvent(QMouseEvent*) override;

public slots:
    void updateLabel();
    void addDays(qint64);
    void resetTime(qint64);
    void setDate(const QDate &date);
    void setDayTimeLabel(bool);
    void setCalendarBlocK(bool);

signals:
    void dateChanged(const QDate&);

private slots:
    void deleteCalendar();

private:
    CalendarStatus m_eStatus;
    ShowDay        m_eShowDay;
    Calendar*      m_pCalendar;
    QDate          m_date;
};


#endif // TIMELABEL_H
