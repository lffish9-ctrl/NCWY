#include "Executer.h"

Executer::Executer(filter_group* group,QObject *parent)
    : QThread{parent}
{
    g = group;
    l = g->getFilterList();
    std::ifstream fin("./key",std::ios::binary);
    if (fin.is_open()){
        fin.read(reinterpret_cast<char*>(&cred), sizeof(cred));
        fin.close();
    }
}

void Executer::run(){
    for (filter* f : l){
        if (m_stop) break;
        if (f){
            if (m_stop) break;
            if (f->getEnabled()){
                if (m_stop) break;
                f->writeLog("开始执行总第" + QString::number(f->total_scan + 1) + "次搜索");
                if (m_stop) break;
                QStringList video_list = search(10,f);
                QStringList bvid_list = {};
                bvid_list.reserve(video_list.size());
                for (const QString &str : video_list) {
                    int spaceIndex = str.indexOf(' ');
                    bvid_list.append(spaceIndex == -1 ? str : str.left(spaceIndex));
                }
                if (m_stop) break;
                QString list_log = video_list.join(",");
                if (m_stop) break;
                if (video_list.isEmpty()){
                    if (m_stop) break;
                    f->writeLog("没有视频命中规则");
                }else f->writeLog("视频" + list_log + "命中规则，尝试举报");
                if (m_stop) break;
                int success = 0;
                int failure = 0;
                for (QString bvid : bvid_list){
                    if (m_stop) break;
                    if (appeal(bvid,f)){
                        if (m_stop) break;
                        f->addAppealed(bvid);
                        ++success;
                        ++f->total_op;
                        ++f->success_op;
                        f->writeLog(bvid + "举报成功");
                    }else {
                        if (m_stop) break;
                        ++f->total_op;
                        ++failure;
                        f->writeLog(bvid + "举报失败");
                    }
                }
                ++f->total_scan;
                f->prev_scan_time = std::time(0);
                f->next_scan_time = f->prev_scan_time + (60 * g->getInterval());
                if (m_stop) break;
                f->writeLog("总第" + QString::number(f->total_scan) + "次搜索执行完毕，成功" + QString::number(success) + "，失败" + QString::number(failure));
                if (m_stop) break;
                g->writeConfig();
                if (m_stop) break;
                emit finished();
            }
        }else continue;
    }
}

QStringList Executer::search(int count,filter* fil){
    QStringList args_part = {};
    args_part.push_back("-sessdata");
    args_part.push_back(cred.SESSDATA);
    args_part.push_back("-bili_jct");
    args_part.push_back(cred.bili_jct);
    args_part.push_back("-buvid3");
    args_part.push_back(cred.buvid3);
    args_part.push_back("-dedeuserid");
    args_part.push_back(cred.dedeuserid);
    args_part.push_back("-ac_time_value");
    args_part.push_back(cred.ac_time_value);
    args_part.push_back("-n");
    args_part.push_back(QString::number(count));
    args_part.push_back("-bf");
    args_part.push_back(QString::number(fil->getBefore()));
    args_part.push_back("-af");
    args_part.push_back(QString::number(fil->getAfter()));
    QStringList up_is = fil->getUpIsList();
    up_is.push_front("-up");
    QStringList up_is_not = fil->getUpIsNotList();
    up_is_not.push_front("-nup");
    QStringList contains = fil->getContainsList();
    contains.push_front("-ctns");
    QStringList not_contains = fil->getNotContainsList();
    not_contains.push_front("-nctns");
    QStringList appealed = fil->getAppealed();
    appealed.push_front("-ignore");
    QStringList args = {};
    args<<args_part<<up_is<<up_is_not<<contains<<not_contains<<appealed;
    PyWorker worker(nullptr);
    worker.execute("./utilities/search.py",args);
    if (worker.isSuccess()){
        return worker.outputLines();
    }else {
        return {};
    }
}

bool Executer::appeal(QString bvid,filter* fil){
    QStringList args = {};
    args.push_back("-sessdata");
    args.push_back(cred.SESSDATA);
    args.push_back("-bili_jct");
    args.push_back(cred.bili_jct);
    args.push_back("-buvid3");
    args.push_back(cred.buvid3);
    args.push_back("-dedeuserid");
    args.push_back(cred.dedeuserid);
    args.push_back("-ac_time_value");
    args.push_back(cred.ac_time_value);
    args.push_back("-v");
    args.push_back(bvid);
    args.push_back("-t");
    args.push_back(QString::number(fil->atype));
    args.push_back("-rbvid");
    args.push_back(fil->abvid);
    args.push_back("-r");
    args.push_back(fil->areason);
    PyWorker worker(nullptr);
    worker.execute("./utilities/appeal.py",args);
    if (worker.isSuccess()){
        return true;
    }else {
        return false;
    }
}