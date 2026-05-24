#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QSplitter>
#include <QPushButton>
#include <QTreeWidget>
#include <QLabel>
#include <QToolBar>
#include <QTableWidget>
#include <QFrame>
#include <QGroupBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QCoreApplication>
#include <QDir>
#include <QIcon>
#include <QAction>
#include <QInputDialog>
#include <QMessageBox>
#include <QList>
#include <QListWidget>
#include <QListWidgetItem>
#include <QHeaderView>
#include <climits>
#include <algorithm>
#include <QDateTime>
#include <cstring>
#include <fstream>
#include <QStringList>
#include <QTimer>
#include <ctime>
#include <QProcess>
#include <QObject>
#include "filter_group.h"
#include "CredDiag.h"
#include "CreateFilterWindow.h"
#include "Executer.h"
#include "credential.h"
#include "py_worker.h"

#define DB_PATH QCoreApplication::applicationDirPath() + QDir::separator() + "main.db"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void reload();
    void clear_center();
    void clear_bottom();
    void getCred();
    void checkCred();
    void onEditFilterAccepted(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason);
    void refreshFilter();
    void onCreateFilterWindowAccepted(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QList<filter_group*> gList {};
    QVBoxLayout* main_layout = nullptr;
    QToolBar* toolbar = nullptr;
    QSplitter* splitter = nullptr;
    QTreeWidget* left = nullptr;
    QFrame* center = nullptr;
    QFrame* right = nullptr;
    QVBoxLayout* center_layout = nullptr;
    QVBoxLayout* right_layout = nullptr;
    QLabel* filter_list_title = nullptr;
    QTableWidget* filter_list = nullptr;
    QLabel* stats_title = nullptr;
    QTableWidget* stats = nullptr;
    QLabel* details_title = nullptr;
    QWidget* details = nullptr;
    QLabel* create_time = nullptr;
    QLabel* total_scan = nullptr;
    QLabel* total_op = nullptr;
    QLabel* success_op = nullptr;
    QLabel* prev_scan_time = nullptr;
    QLabel* next_scan_time = nullptr;
    QGridLayout* details_layout = nullptr;
    QGroupBox* right_group = nullptr;
    QGroupBox* right_filter = nullptr;
    void show_group(QString group_name);
    filter* current_filter = nullptr;
    filter_group* current_group = nullptr;
    QListWidget* group_actions = nullptr;
    QListWidget* filter_actions = nullptr;
    QListWidgetItem* new_filter = nullptr;
    QListWidgetItem* start_stop = nullptr;
    QListWidgetItem* run_once = nullptr;
    QListWidgetItem* change_interval = nullptr;
    QListWidgetItem* grename = nullptr;
    QListWidgetItem* gdelete = nullptr;
    QListWidgetItem* enable_disable = nullptr;
    QListWidgetItem* edit = nullptr;
    QListWidgetItem* frename = nullptr;
    QListWidgetItem* fdelete = nullptr;
    QVBoxLayout* right_group_layout = nullptr;
    QVBoxLayout* right_filter_layout = nullptr;
    credential cred = {};
    QTimer* credTimer = nullptr;
    unsigned activated_groups_count = 0;
    QLabel* permanent = nullptr;
    QLabel* activated_groups_label = nullptr;

private slots:
    void show_filters(QTreeWidgetItem* item);
    void show_filter(QTableWidgetItem* item);
    void do_group_actions(QListWidgetItem* item);
    void do_filter_actions(QListWidgetItem* item);
};
#endif // MAINWINDOW_H
