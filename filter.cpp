#include "filter.h"
#include "mainwindow.h"

filter::filter(int id,qint64 before, qint64 after,QObject *parent)
    : QObject{parent}
{
    this->id = id;
    this->after = after;
    this->before = before;
    return;
}

void filter::setAfter(qint64 after){
    this->after = after;
    return;
}

void filter::setBefore(qint64 before){
    this->before = before;
    return;
}


void filter::addContains(QString str){
    contains.push_back(str);
    return;
}

void filter::addNotContains(QString str){
    not_contains.push_back(str);
    return;
}

void filter::addUpIs(QString str){
    up_is.push_back(str);
    return;
}

void filter::addUpIsNot(QString str){
    up_is_not.push_back(str);
    return;
}

int filter::getId() const{
    return id;
}

int filter::getAfter() const{
    return after;
}

int filter::getBefore() const{
    return before;
}

const QList<QString>& filter::getContainsList() const{
    const QList<QString>& x = contains;
    return x;
}

const QList<QString>& filter::getNotContainsList() const{
    const QList<QString>& x = not_contains;
    return x;
}

const QList<QString>& filter::getUpIsList() const{
    const QList<QString>& x = up_is;
    return x;
}

const QList<QString>& filter::getUpIsNotList() const{
    const QList<QString>& x = up_is_not;
    return x;
}

void filter::setName(QString name){
    this->name = name;
}

QString filter::getName() const{
    return name;
}

void filter::setEnabled(bool enabled){
    this->enabled = enabled;
    return;
}

bool filter::getEnabled() const{
    return enabled;
}

void filter::setCreateTime(qint64 create_time){
    this->create_time = create_time;
    return;
}

qint64 filter::getCreateTime() const{
    return create_time;
}

const QList<QString>& filter::getLogsList() const{
    return logs;
}

void filter::clearSpecialRules(){
    up_is.clear();
    up_is_not.clear();
    contains.clear();
    not_contains.clear();
    appealed_videos.clear();
}

void filter::writeLog(QString log){
    QString text = QString::number(std::time(0)) + "L" +log;
    logs.push_back(text);
    emit needRefresh();
}

void filter::addAppealed(QString bvid){
    appealed_videos.push_back(bvid);
}

void filter::loadLog(QString log){
    logs.push_back(log);
}

QStringList filter::getAppealed() const{
    return appealed_videos;
}