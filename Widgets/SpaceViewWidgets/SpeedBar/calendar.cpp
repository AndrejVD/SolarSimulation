#include "calendar.h"

Calendar::Calendar(QWidget *parent)
    : QCalendarWidget{parent} {}

void Calendar::closeEvent(QCloseEvent *event) {
    emit calendarClosed();
    QCalendarWidget::closeEvent(event);
}
