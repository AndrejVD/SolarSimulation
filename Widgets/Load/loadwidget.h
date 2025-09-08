#ifndef LOADWIDGET_H
#define LOADWIDGET_H

#include <QWidget>

class Throbber;
class QLabel;

class LoadWidget : public QWidget {
    Q_OBJECT
public:

    explicit LoadWidget(QWidget* parent = nullptr);

    void showEvent(QShowEvent *event) override;

    void hideEvent(QHideEvent *event) override;

    void setText(const QString &newText);
    void setTimerTime(int newTime);

public slots:
    void increases();
    void startTimer();
    void stopTaimer();

private:
    QString   m_steText;
    Throbber* m_pBar;
    QLabel*   m_pLabel;
    QTimer*   m_pTimer;
    int       m_nTimerTime;
};

#endif // LOADWIDGET_H
