#ifndef CREDDIAG_H
#define CREDDIAG_H

#include <QDialog>
#include <QLineEdit>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QVBoxLayout>

class CredDiag : public QDialog
{
    Q_OBJECT
public:
    explicit CredDiag(QWidget *parent = nullptr);
    const QString getSessdata() const;
    const QString getBiliJct() const;
    const QString getBuvid3() const;
    const QString getDedeuserid() const;
    const QString getAcTimeValue() const;

private:

    QVBoxLayout* main_layout = nullptr;
    QFormLayout* layout = nullptr;
    QLineEdit* sessdata = nullptr;
    QLineEdit* bili_jct = nullptr;
    QLineEdit* buvid3 = nullptr;
    QLineEdit* dedeuserid = nullptr;
    QLineEdit* ac_time_value = nullptr;

};

#endif // CREDDIAG_H
