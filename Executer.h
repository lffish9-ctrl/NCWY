#ifndef EXECUTER_H
#define EXECUTER_H

#include <QThread>
#include <QList>
#include <QStringList>
#include <fstream>
#include <QAtomicInt>
#include "filter_group.h"
#include "credential.h"
#include "py_worker.h"

class Executer : public QThread
{
    Q_OBJECT
public:
    explicit Executer(filter_group* group,QObject *parent = nullptr);
    void stop() { m_stop = true; }
protected:
    void run() override;
    QStringList search(int count,filter* fil);
    bool appeal(QString bvid,filter* fil);
private:
    filter_group* g = nullptr;
    QList<filter*> l = {};
    credential cred = {};
    QAtomicInt m_stop = 0;
signals:
    void finished();
};

#endif // EXECUTER_H
