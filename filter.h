#ifndef FILTER_H
#define FILTER_H

#include <QObject>
#include <ctime>
#include <QStringList>

enum app_type {illegal,pron,vulgar,gambled_scams,violent,personal_attack,plagiarism,bad_for_youngs,clickbait,political_rumors,unreal_event,other,lead_war,cannot_charge,unreal_copyright,illegal_popularize,illegal_other,dangerous,other_new,cooperate_infringement,infringement,video_infringement,discomfort,illegal_url};

class filter : public QObject
{
    Q_OBJECT
public:
    explicit filter(int id, qint64 before, qint64 after, QObject *parent = nullptr);
    void setBefore(qint64 before);
    void setAfter(qint64 after);
    void addContains(QString str);
    void addNotContains(QString str);
    void addUpIs(QString str);
    void addUpIsNot(QString str);
    int getId() const;
    int getAfter() const;
    int getBefore() const;
    const QList<QString>& getContainsList() const;
    const QList<QString>& getNotContainsList() const;
    const QList<QString>& getUpIsList() const;
    const QList<QString>& getUpIsNotList() const;
    const QList<QString>& getLogsList() const;
    void setName(QString name);
    QString getName() const;
    void setEnabled(bool enabled);
    bool getEnabled() const;
    int total_scan = 0;
    int total_op = 0;
    int success_op = 0;
    qint64 prev_scan_time = 0;
    qint64 next_scan_time = 0;
    void setCreateTime(qint64 create_time);
    qint64 getCreateTime() const;
    app_type atype = video_infringement;
    QString areason = {};
    QString abvid = {};
    void clearSpecialRules();
    void writeLog(QString log);
    void loadLog(QString log);
    void addAppealed(QString bvid);
    QStringList getAppealed() const;

private:
    int id = 0;
    QString name {};
    qint64 before = -1;
    qint64 after = -1;
    QList<QString> contains {};
    QList<QString> not_contains {};
    QList<QString> up_is {};
    QList<QString> up_is_not {};
    QList<QString> logs {};
    bool enabled = true;
    qint64 create_time = 0;
    QStringList appealed_videos = {};
signals:
    void needRefresh();
};

#endif // FILTER_H
