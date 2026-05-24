#include "filter_group.h"
#include "mainwindow.h"

filter_group::filter_group(QString db_path, QString group_name, qint64 interval, QObject *parent)
    : QObject{parent}
{
    this->db_path = db_path;
    const QRegularExpression rex(
        "^[a-zA-Z_][a-zA-Z0-9_]*$",
        QRegularExpression::CaseInsensitiveOption
        );
    if (!rex.match(group_name).hasMatch()){
        throw std::invalid_argument(
            QString("非法的规则组名称: %1. 规则组名称只能包含字母、数字和下划线，不能为空且不能以数字开头")
                .arg(group_name)
                .toStdString()
            );
    }
    this->group_name = group_name;
    this->interval = interval;
    QSqlDatabase db;
    db = QSqlDatabase::addDatabase("QSQLITE", this->group_name);
    db.setDatabaseName(this->db_path);
    if (db.open()){
        QSqlQuery query(db);
        query.exec("PRAGMA foreign_keys = ON");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,name TEXT UNIQUE NOT NULL,after INTEGER,before INTEGER,create_time INTEGER NOT NULL,total_scan INTEGER NOT NULL,total_op INTEGER NOT NULL,success_op INTEGER NOT NULL,prev_scan_time INTEGER NOT NULL,next_scan_time INTEGER NOT NULL,atype INTEGAR NOT NULL,abvid TEXT, areason TEXT, is_enabled BOOLEAN NOT NULL DEFAULT TRUE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_appealed_videos(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL, appealed_videos TEXT NOT NULL,CONSTRAINT fk_appealed_videos FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_logs(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL, log TEXT NOT NULL,CONSTRAINT fk_logs FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_contains(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL,contains TEXT NOT NULL,CONSTRAINT fk_contains FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_not_contains(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL,contains TEXT NOT NULL,CONSTRAINT fk_not_contains FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_up_is(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL,up_is TEXT NOT NULL,CONSTRAINT fk_up_is FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        query.exec("CREATE TABLE IF NOT EXISTS " + this->group_name + "_up_is_not(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,filter_id INTEGER NOT NULL,up_is_not TEXT NOT NULL,CONSTRAINT fk_up_is_not FOREIGN KEY (filter_id)  REFERENCES "+ this->group_name +"(id) ON DELETE CASCADE ON UPDATE CASCADE)");
        if (query.exec("SELECT id,name, after, before,create_time, total_scan, total_op, success_op,prev_scan_time, next_scan_time, atype, abvid, areason, is_enabled FROM " + this->group_name)) {
            while (query.next()) {
                int id = query.value("id").toInt();
                bool enabled = query.value("is_enabled").toBool();
                app_type atype = static_cast<app_type>(query.value("atype").toInt());
                QString name = query.value("name").toString();
                QVariant afterVariant = query.value("after");
                qint64 after = afterVariant.isNull() ? -1 : afterVariant.toLongLong();
                QVariant beforeVariant = query.value("before");
                qint64 before = beforeVariant.isNull() ? -1 : beforeVariant.toLongLong();
                qint64 create_time = query.value("create_time").toLongLong();
                qint64 prev_scan_time = query.value("prev_scan_time").toLongLong();
                qint64 next_scan_time = query.value("next_scan_time").toLongLong();
                int total_scan = query.value("total_scan").toInt();
                int total_op = query.value("total_op").toInt();
                int success_op = query.value("success_op").toInt();
                QString abvid = query.value("abvid").toString();
                QString areason = query.value("areason").toString();
                filter* fil = new filter(id,before,after,this);
                fil->setName(name);
                fil->setCreateTime(create_time);
                fil->prev_scan_time = prev_scan_time;
                fil->next_scan_time = next_scan_time;
                fil->total_scan = total_scan;
                fil->total_op = total_op;
                fil->success_op = success_op;
                fil->atype = atype;
                fil->abvid = abvid;
                fil->areason = areason;
                fil->setEnabled(enabled);
                filters.push_back(fil);
            }
        }

        if (query.exec("SELECT filter_id, logs FROM " + this->group_name + "_logs")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString log = query.value("logs").toString();
                for (filter* fil : filters){
                    qDebug()<<log<<"1";
                    if (fil->getId() == filter_id){
                        fil->loadLog(log);
                    }
                }
            }
        }

        if (query.exec("SELECT filter_id, appealed_videos FROM " + this->group_name + "_appealed_videos")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString appealed_video = query.value("appealed_videos").toString();
                for (filter* fil : filters){
                    if (fil->getId() == filter_id){
                        fil->addAppealed(appealed_video);
                    }
                }
            }
        }

        if (query.exec("SELECT filter_id, contains FROM " + this->group_name + "_contains")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString contains = query.value("contains").toString();
                for (filter* fil : filters){
                    if (fil->getId() == filter_id){
                        fil->addContains(contains);
                    }
                }
            }
        }

        if (query.exec("SELECT filter_id, not_contains FROM " + this->group_name + "_not_contains")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString not_contains = query.value("not_contains").toString();
                for (filter* fil : filters){
                    if (fil->getId() == filter_id){
                        fil->addNotContains(not_contains);
                    }
                }
            }
        }
        if (query.exec("SELECT filter_id, up_is FROM " + this->group_name + "_up_is")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString up_is = query.value("up_is").toString();
                for (filter* fil : filters){
                    if (fil->getId() == filter_id){
                        fil->addUpIs(up_is);
                    }
                }
            }
        }
        if (query.exec("SELECT filter_id, up_is_not FROM " + this->group_name + "_up_is_not")) {
            while (query.next()) {
                int filter_id = query.value("filter_id").toInt();
                QString up_is_not = query.value("up_is_not").toString();
                for (filter* fil : filters){
                    if (fil->getId() == filter_id){
                        fil->addUpIsNot(up_is_not);
                    }
                }
            }
        }
        query.clear();
        db.close();
        db = QSqlDatabase();
        QSqlDatabase::removeDatabase(this->group_name);
    }else {
        throw std::runtime_error(QString("规则组对象构造时打开数据库失败: %1")
                                     .arg(db.lastError().text()).toStdString());
    }
}


void filter_group::writeConfig(void) const
{
    {
        QSqlDatabase db;
        db = QSqlDatabase::addDatabase("QSQLITE", this->group_name);
        db.setDatabaseName(db_path);

        if (!db.open()) {
            throw std::runtime_error(QString("规则组对象写入配置时打开数据库失败: %1")
                                         .arg(db.lastError().text()).toStdString());
        }

        QSqlQuery query(db);
        if (!query.exec("BEGIN TRANSACTION")) {
            db.close();
            db = QSqlDatabase();
            QSqlDatabase::removeDatabase(this->group_name);
            throw std::runtime_error(QString("开启事务失败: %1")
                                         .arg(query.lastError().text()).toStdString());
        }

        try {
            query.exec("PRAGMA foreign_keys = ON");

            query.exec("DELETE FROM " + this->group_name + "_logs");
            query.exec("DELETE FROM " + this->group_name + "_appealed_videos");
            query.exec("DELETE FROM " + this->group_name + "_contains");
            query.exec("DELETE FROM " + this->group_name + "_not_contains");
            query.exec("DELETE FROM " + this->group_name + "_up_is");
            query.exec("DELETE FROM " + this->group_name + "_up_is_not");
            query.exec("DELETE FROM " + this->group_name);

            // 重置自增ID计数器
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_appealed_videos'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_logs'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_contains'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_not_contains'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_up_is'");
            query.exec("DELETE FROM sqlite_sequence WHERE name='" + this->group_name + "_up_is_not'");

            // 准备插入主表数据的查询
            QSqlQuery insertFilterQuery(db);
            insertFilterQuery.prepare(
                "INSERT INTO " + this->group_name + " (after, before, name, create_time, total_scan, total_op, success_op, prev_scan_time, next_scan_time, atype, abvid, areason, is_enabled) VALUES (:after, :before, :name, :create_time, :total_scan, :total_op, :success_op, :prev_scan_time, :next_scan_time, :atype, :abvid, :areason, :is_enabled)"
                );

            // 准备插入各个子表数据的查询
            QSqlQuery insertLogsQuery(db);
            insertLogsQuery.prepare(
                "INSERT INTO " + this->group_name + "_logs (filter_id, log) VALUES (:filter_id, :log)"
                );

            QSqlQuery insertAppealedVideosQuery(db);
            insertAppealedVideosQuery.prepare(
                "INSERT INTO " + this->group_name + "_appealed_videos (filter_id, appealed_videos) VALUES (:filter_id, :appealed_videos)"
                );

            QSqlQuery insertContainsQuery(db);
            insertContainsQuery.prepare(
                "INSERT INTO " + this->group_name + "_contains (filter_id, contains) VALUES (:filter_id, :contains)"
                );

            QSqlQuery insertNotContainsQuery(db);
            insertNotContainsQuery.prepare(
                "INSERT INTO " + this->group_name + "_not_contains (filter_id, contains) VALUES (:filter_id, :contains)"
                );

            QSqlQuery insertUpIsQuery(db);
            insertUpIsQuery.prepare(
                "INSERT INTO " + this->group_name + "_up_is (filter_id, up_is) VALUES (:filter_id, :up_is)"
                );

            QSqlQuery insertUpIsNotQuery(db);
            insertUpIsNotQuery.prepare(
                "INSERT INTO " + this->group_name + "_up_is_not (filter_id, up_is_not) VALUES (:filter_id, :up_is_not)"
                );

            // 遍历所有过滤器，写入数据库
            for (filter* fil : filters) {
                // 写入主表数据
                insertFilterQuery.bindValue(":after", (fil->getAfter() == -1) ? QVariant() : fil->getAfter());
                insertFilterQuery.bindValue(":before", (fil->getBefore() == -1) ? QVariant() : fil->getBefore());
                insertFilterQuery.bindValue(":name", fil->getName());
                insertFilterQuery.bindValue(":create_time", fil->getCreateTime());
                insertFilterQuery.bindValue(":total_scan", fil->total_scan);
                insertFilterQuery.bindValue(":total_op", fil->total_op);
                insertFilterQuery.bindValue(":success_op", fil->success_op);
                insertFilterQuery.bindValue(":prev_scan_time", fil->prev_scan_time);
                insertFilterQuery.bindValue(":next_scan_time", fil->next_scan_time);
                insertFilterQuery.bindValue(":atype", fil->atype);
                insertFilterQuery.bindValue(":abvid", fil->abvid);
                insertFilterQuery.bindValue(":areason", fil->areason);
                insertFilterQuery.bindValue(":is_enabled", fil->getEnabled());

                if (!insertFilterQuery.exec()) {
                    throw std::runtime_error(QString("写入过滤器主表失败: %1")
                                                 .arg(insertFilterQuery.lastError().text()).toStdString());
                }

                // 获取刚插入的过滤器ID
                int newFilterId = insertFilterQuery.lastInsertId().toInt();


                // 写入appealed_videos子表
                const QList<QString>& appealedVideosList = fil->getAppealed();
                for (const QString& appealed_video : appealedVideosList) {
                    insertAppealedVideosQuery.bindValue(":filter_id", newFilterId);
                    insertAppealedVideosQuery.bindValue(":appealed_videos", appealed_video);
                    if (!insertAppealedVideosQuery.exec()) {
                        throw std::runtime_error(QString("写入appealed_videos表失败: %1")
                                                     .arg(insertLogsQuery.lastError().text()).toStdString());
                    }
                }

                // 写入logs子表
                const QList<QString>& logsList = fil->getLogsList();
                for (const QString& logs : logsList) {
                    insertLogsQuery.bindValue(":filter_id", newFilterId);
                    insertLogsQuery.bindValue(":log", logs);
                    if (!insertLogsQuery.exec()) {
                        throw std::runtime_error(QString("写入logs表失败: %1")
                                                     .arg(insertLogsQuery.lastError().text()).toStdString());
                    }
                }

                // 写入contains子表
                const QList<QString>& containsList = fil->getContainsList();
                for (const QString& contains : containsList) {
                    insertContainsQuery.bindValue(":filter_id", newFilterId);
                    insertContainsQuery.bindValue(":contains", contains);
                    if (!insertContainsQuery.exec()) {
                        throw std::runtime_error(QString("写入contains表失败: %1")
                                                     .arg(insertContainsQuery.lastError().text()).toStdString());
                    }
                }

                // 写入not_contains子表
                const QList<QString>& notContainsList = fil->getNotContainsList();
                for (const QString& notContains : notContainsList) {
                    insertNotContainsQuery.bindValue(":filter_id", newFilterId);
                    insertNotContainsQuery.bindValue(":contains", notContains);
                    if (!insertNotContainsQuery.exec()) {
                        throw std::runtime_error(QString("写入not_contains表失败: %1")
                                                     .arg(insertNotContainsQuery.lastError().text()).toStdString());
                    }
                }

                // 写入up_is子表
                const QList<QString>& upIsList = fil->getUpIsList();
                for (const QString& upIs : upIsList) {
                    insertUpIsQuery.bindValue(":filter_id", newFilterId);
                    insertUpIsQuery.bindValue(":up_is", upIs);
                    if (!insertUpIsQuery.exec()) {
                        throw std::runtime_error(QString("写入up_is表失败: %1")
                                                     .arg(insertUpIsQuery.lastError().text()).toStdString());
                    }
                }

                // 写入up_is_not子表
                const QList<QString>& upIsNotList = fil->getUpIsNotList();
                for (const QString& upIsNot : upIsNotList) {
                    insertUpIsNotQuery.bindValue(":filter_id", newFilterId);
                    insertUpIsNotQuery.bindValue(":up_is_not", upIsNot);
                    if (!insertUpIsNotQuery.exec()) {
                        throw std::runtime_error(QString("写入up_is_not表失败: %1")
                                                     .arg(insertUpIsNotQuery.lastError().text()).toStdString());
                    }
                }
            }

            // 提交事务
            if (!query.exec("COMMIT")) {
                throw std::runtime_error(QString("提交事务失败: %1")
                                             .arg(query.lastError().text()).toStdString());
            }

        } catch (...) {
            // 发生错误时回滚事务
            query.exec("ROLLBACK");
            db.close();
            db = QSqlDatabase();
            QSqlDatabase::removeDatabase(this->group_name);
            throw; // 重新抛出异常
        }
        db.close();
    }
    QSqlDatabase::removeDatabase(this->group_name);
}

QString filter_group::getName(void) const{
    return group_name;
}

const QList<filter*>& filter_group::getFilterList() const{
    const QList<filter*>& x = filters;
    return x;
}

void filter_group::setInterval(qint64 interval){
    this->interval = interval;
    return;
}

qint64 filter_group::getInterval() const{
    return interval;
}

void filter_group::addFilter(filter* fil){
    this->filters.push_back(fil);
}

void filter_group::setName(QString name){
    const QRegularExpression rex(
        "^[a-zA-Z_][a-zA-Z0-9_]*$",
        QRegularExpression::CaseInsensitiveOption
        );
    if (!rex.match(name).hasMatch()){
        throw std::invalid_argument(
            QString("非法的规则组名称: %1. 规则组名称只能包含字母、数字和下划线，不能为空且不能以数字开头")
                .arg(name)
                .toStdString()
            );
    }else group_name = name;
}

void filter_group::deleteFilter(filter* fil){
    filters.removeAll(fil);
}