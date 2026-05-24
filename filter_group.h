#ifndef FILTER_GROUP_H
#define FILTER_GROUP_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include "filter.h"
#include <QList>
#include <QRegularExpression>
#include <QSqlRecord>

class filter_group : public QObject
{
    Q_OBJECT
public:
    explicit filter_group(QString db_path, QString group_name, qint64 interval, QObject *parent = nullptr);
    void writeConfig(void) const;
    QString getName(void) const;
    const QList<filter*>& getFilterList() const;
    void setInterval(qint64 interval);
    qint64 getInterval() const;
    void addFilter(filter* fil);
    void setName(QString name);
    void deleteFilter(filter* fil);
    bool is_running = false;
private:
    QString group_name = "";
    QString db_path = "";
    qint64  interval = 0;
    QList<filter*> filters {};
signals:
};

#endif // FILTER_GROUP_H
