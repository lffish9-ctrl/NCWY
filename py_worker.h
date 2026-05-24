#ifndef PY_WORKER_H
#define PY_WORKER_H

#include <QObject>
#include <QStringList>

class PyWorker : public QObject
{
    Q_OBJECT

public:
    explicit PyWorker(QObject *parent = nullptr);

    // 执行 Python 脚本，阻塞当前线程直至脚本运行结束
    void execute(const QString &path, const QStringList &args);

    // 获取脚本运行期间的所有输出（不包含最后的 "done" 行）
    QStringList outputLines() const;

    // 判断脚本是否成功结束（最后一行输出为 "done"）
    bool isSuccess() const;

private:
    QStringList m_outputLines = {};   // 存储脚本输出行
    bool m_successFlag = false;          // 成功标志位
};

#endif // PY_WORKER_H