#ifndef CALENDAR_H
#define CALENDAR_H

#include <QCalendarWidget>

class Calendar : public QCalendarWidget {
    Q_OBJECT
public:
    explicit Calendar(QWidget *parent = nullptr);
    ~Calendar() = default;

    void closeEvent(QCloseEvent *event) override;

signals:
    void calendarClosed();
};

#endif // CALENDAR_H
