#include "py_worker.h"
#include <QProcess>
#include <QDebug>
#include <QProcessEnvironment>

PyWorker::PyWorker(QObject *parent)
    : QObject(parent)
    , m_successFlag(false)
{
}

void PyWorker::execute(const QString &path, const QStringList &args)
{
    // 清空上一次的执行结果
    m_outputLines.clear();
    m_successFlag = false;

    QProcess process;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONIOENCODING", "utf-8");
    process.setProcessEnvironment(env);
    process.setProgram("python");                       // 可根据需要改为 "python3"
    process.setArguments(QStringList() << path << args);
    process.setProcessChannelMode(QProcess::MergedChannels); // 合并标准输出和标准错误

    process.start();
    if (!process.waitForStarted()) {
        qWarning() << "Failed to start Python interpreter:" << process.errorString();
        return;
    }

    // 实时读取脚本输出，直到进程结束
    while (process.state() == QProcess::Running) {
        if (process.waitForReadyRead(100)) {
            while (process.canReadLine()) {
                QByteArray line = process.readLine();
                QString lineStr = QString::fromUtf8(line).trimmed();
                m_outputLines.push_back(lineStr);
            }
        }
    }

    // 进程结束后，读取残留的输出数据
    if (process.waitForReadyRead(100)) {
        while (process.canReadLine()) {
            QByteArray line = process.readLine();
            QString lineStr = QString::fromUtf8(line).trimmed();
            m_outputLines.push_back(lineStr);
        }
    }

    // 根据最后一行输出设置成功标志位，并移除 "done"
    if (m_outputLines.isEmpty()) {
        m_successFlag = false;
    } else {
        if (m_outputLines.last() == "done") {
            m_successFlag = true;
            m_outputLines.pop_back();   // 输出列表不包含 "done"
        } else {
            m_successFlag = false;
        }
    }
}

QStringList PyWorker::outputLines() const
{
    return m_outputLines;
}

bool PyWorker::isSuccess() const
{
    return m_successFlag;
}