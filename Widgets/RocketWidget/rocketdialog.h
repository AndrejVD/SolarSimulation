#ifndef ROCKETDIALOG_H
#define ROCKETDIALOG_H

#include <QDialog>

class RocketDialog : public QDialog {
    Q_OBJECT
public:
    explicit RocketDialog (int, QWidget* pwgt = 0);
    ~RocketDialog() = default;

    QString getRocketName() const;

public slots:
    void setRocket(const QString& _rocket);

private:
    QString m_strCurrentRocket;
};

#endif // ROCKETDIALOG_H
