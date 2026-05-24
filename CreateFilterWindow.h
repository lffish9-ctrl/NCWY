#ifndef CREATEFILTERWINDOW_H
#define CREATEFILTERWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QCalendarWidget>
#include <QDate>
#include <QTimeZone>
#include <QDateTime>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QLineEdit>
#include <QScreen>
#include <QStyle>
#include <QRegularExpression>
#include <QMessageBox>
#include <QApplication>
#include "filter.h"

class CreateFilterWindow : public QWidget
{
    Q_OBJECT
public:
    explicit CreateFilterWindow(QWidget *parent = nullptr);
    CreateFilterWindow(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason,QWidget* parent = nullptr);

private:
    QVBoxLayout* layout = nullptr;
    QLabel* before_label = nullptr;
    QLabel* after_label = nullptr;
    QLabel* up_is_label = nullptr;
    QLabel* up_is_not_label = nullptr;
    QLabel* contains_label = nullptr;
    QLabel* not_contains_label = nullptr;
    QLabel* appeal_type_label = nullptr;
    QLabel* appeal_reason_label = nullptr;
    QCalendarWidget* before = nullptr;
    QCalendarWidget* after = nullptr;
    QTextEdit* up_is = nullptr;
    QTextEdit* up_is_not = nullptr;
    QTextEdit* contains = nullptr;
    QTextEdit* not_contains = nullptr;
    QPushButton* ok_btn = nullptr;
    QPushButton* cancel_btn = nullptr;
    QHBoxLayout* btns_layout = nullptr;
    QCheckBox* is_before = nullptr;
    QCheckBox* is_after = nullptr;
    QComboBox* appeal_type = nullptr;
    QTextEdit* appeal_reason = nullptr;
    QLineEdit* bvid = nullptr;
    QLineEdit* name = nullptr;
    QHBoxLayout* fixed_layout = nullptr;
    QVBoxLayout* layout2 = nullptr;
    bool is_accepted = false;


signals:
    void accepted(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason);
    void rejected();

protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // CREATEFILTERWINDOW_H
