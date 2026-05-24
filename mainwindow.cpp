#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //UI初始化
    ui->setupUi(this);
    setWindowTitle("NCWY");
    delete ui->centralwidget->layout();
    main_layout = new QVBoxLayout();
    this->resize(1024,768);
    //凭据初始化
    bool have_cred = false;
    {
        std::ifstream fin("./key",std::ios::binary);
        if (fin.is_open()){
            fin.read(reinterpret_cast<char*>(&cred), sizeof(cred));
            fin.close();
            have_cred = true;
        }else {
            std::ofstream cred_init("./key",std::ios::binary);
            if (cred_init.is_open()){
                cred_init.write(reinterpret_cast<const char*>(&cred), sizeof(cred));
                cred_init.close();
            }else {
                exit(EXIT_FAILURE);
            }
        }
    }
    //工具栏初始化
    toolbar = new QToolBar(this);
    QAction *actionNew = new QAction(QIcon(":/resources/group.png"), "新建规则组", this);
    QAction *actionCredential = new QAction(QIcon(":/key.png"),"更改凭据",this);
    toolbar->addAction(actionNew);
    toolbar->addAction(actionCredential);
    QIcon icon(":/resources/group.png");
    connect(actionNew,&QAction::triggered,[=](){
        if (activated_groups_count){
            QMessageBox::warning(this, "提示", "请先停止所有运行中的规则组再更改配置");
            return;
        }
        // 弹出单行文本输入框
        bool ok;
        // 参数：父窗口、标题、提示文字、默认值、返回字符串、确认状态
        QString text = QInputDialog::getText(
            this,
            "新建规则组",
            "规则组名称：",
            QLineEdit::Normal,
            "",
            &ok
            );

        // 判断是否点击确定
        if(ok && !text.isEmpty())
        {
            bool exists = false;
            for (auto group : gList){
                if (group->getName() == text) {
                    QMessageBox::warning(this, "提示", QString("规则组%1已存在").arg(text));
                    exists = true;
                    break;
                }
            }
            if (!exists){
                bool ok1 = false;
                qint64 interval = QInputDialog::getInt(
                    this,
                    "新建规则组",
                    "每次执行的间隔（分钟，0表示从不自动执行）：",
                    0,
                    0,
                    35791,
                    1,
                    &ok1
                    );
                if (ok1){
                    try{
                        filter_group new_group(DB_PATH,text,interval,this);
                        new_group.writeConfig();
                        {
                            QSqlDatabase db;
                            db = QSqlDatabase::addDatabase("QSQLITE","new_group");
                            db.setDatabaseName(DB_PATH);
                            db.open();
                            QSqlQuery query(db);
                            query.exec("CREATE TABLE IF NOT EXISTS groups(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,group_name TEXT UNIQUE NOT NULL,interval INTEGER NOT NULL)");
                            if (!query.exec(QString("INSERT INTO groups (group_name,interval) VALUES ('%1',%2)").arg(text,QString::number(interval)))) {
                                QMessageBox::critical(this,"新建规则组","写入数据库失败：\n" + query.lastError().text());
                            } ;
                            query.clear();
                            db.close();
                        }
                        QSqlDatabase::removeDatabase("new_group");
                        reload();
                    }catch (std::invalid_argument e){
                        QMessageBox::warning(this, "提示", e.what());
                    }
                }

            }
        }
        else if(ok)
        {
            QMessageBox::warning(this, "提示", "规则组名称不能为空");
        }
        // 点取消直接无操作
    });
    connect(actionCredential,&QAction::triggered,this,&MainWindow::getCred);
    this->addToolBar(toolbar);
    //主界面控件构造
    splitter = new QSplitter(Qt::Horizontal,this);
    permanent = new QLabel("MASHIRO KANON FOREVER!!!!!",this);
    activated_groups_label = new QLabel("就绪",this);
    left = new QTreeWidget(this);
    center = new QFrame(this);
    center_layout = new QVBoxLayout();
    right = new QFrame(this);
    right_layout = new QVBoxLayout();
    filter_list_title = new QLabel("规则列表",this);
    filter_list = new QTableWidget(this);
    stats_title = new QLabel("日志",this);
    stats = new QTableWidget(this);
    details_title = new QLabel("规则概要",this);
    details = new QWidget(this);
    details_layout = new QGridLayout();
    create_time = new QLabel(this);
    total_scan = new QLabel(this);
    total_op = new QLabel(this);
    success_op = new QLabel(this);
    prev_scan_time = new QLabel(this);
    next_scan_time = new QLabel(this);
    group_actions = new QListWidget(this);
    filter_actions = new QListWidget(this);
    new_filter = new QListWidgetItem("新建规则");
    start_stop = new QListWidgetItem("启动/停止");
    // run_once = new QListWidgetItem("立即执行一次");
    change_interval = new QListWidgetItem("更改执行间隔");
    grename = new QListWidgetItem("重命名");
    gdelete = new QListWidgetItem("删除");
    group_actions->addItem(new_filter);
    group_actions->addItem(start_stop);
    // group_actions->addItem(run_once);
    group_actions->addItem(change_interval);
    group_actions->addItem(grename);
    group_actions->addItem(gdelete);
    enable_disable = new QListWidgetItem("启用/禁用");
    edit = new QListWidgetItem("编辑");
    frename = new QListWidgetItem("重命名");
    fdelete = new QListWidgetItem("删除");
    filter_actions->addItem(enable_disable);
    filter_actions->addItem(edit);
    filter_actions->addItem(frename);
    filter_actions->addItem(fdelete);
    right_group_layout = new QVBoxLayout();
    right_filter_layout = new QVBoxLayout();
    //左栏配置
    left->setColumnCount(1);
    left->setHeaderHidden(true);
    //中栏配置
    QLabel* create_time_label = new QLabel("创建时间：",this);
    QLabel* total_scan_label = new QLabel("总检测次数：",this);
    QLabel* total_op_label = new QLabel("尝试举报次数：",this);
    QLabel* success_op_label = new QLabel("成功举报次数：",this);
    QLabel* prev_scan_time_label = new QLabel("上一次检测执行于",this);
    QLabel* next_scan_time_label = new QLabel("下一次检测将执行于",this);
    details_layout->addWidget(create_time_label,1,1);
    details_layout->addWidget(create_time,1,2);
    details_layout->addWidget(total_scan_label,1,3);
    details_layout->addWidget(total_scan,1,4);
    details_layout->addWidget(total_op_label,2,1);
    details_layout->addWidget(total_op,2,2);
    details_layout->addWidget(success_op_label,2,3);
    details_layout->addWidget(success_op,2,4);
    details_layout->addWidget(prev_scan_time_label,3,1);
    details_layout->addWidget(prev_scan_time,3,2);
    details_layout->addWidget(next_scan_time_label,3,3);
    details_layout->addWidget(next_scan_time,3,4);
    details->setLayout(details_layout);
    filter_list_title->setStyleSheet("border: 1px solid black; "
                                     "background-color: #E6E6E6");
    stats_title->setStyleSheet("border: 1px solid black; "
                               "background-color: #E6E6E6");
    details_title->setStyleSheet("border: 1px solid black; "
                                 "background-color: #E6E6E6");
    filter_list->setStyleSheet("border: 1px solid black");
    stats->setStyleSheet("border: 1px solid black");
    details->setObjectName("details");
    details->setStyleSheet(
        "QWidget#details {"
        "    border: 1px solid #000000;"
        "    background-color: #FFFFFF;"
        "}"
        );
    center_layout->addWidget(filter_list_title);
    center_layout->addWidget(filter_list);
    center_layout->addWidget(stats_title);
    center_layout->addWidget(stats);
    center_layout->addWidget(details_title);
    center_layout->addWidget(details);
    center->setLayout(center_layout);
    center->setFrameStyle(QFrame::WinPanel | QFrame::Sunken);
    center->setLineWidth(5);
    filter_list->clear();
    filter_list->setEditTriggers(QAbstractItemView::NoEditTriggers);
    filter_list->insertColumn(filter_list->columnCount());
    filter_list->setHorizontalHeaderItem(
        filter_list->columnCount()-1,
        new QTableWidgetItem("No.")
        );
    filter_list->insertColumn(filter_list->columnCount());
    filter_list->setHorizontalHeaderItem(
        filter_list->columnCount()-1,
        new QTableWidgetItem("规则名称")
        );
    filter_list->insertColumn(filter_list->columnCount());
    filter_list->setHorizontalHeaderItem(
        filter_list->columnCount()-1,
        new QTableWidgetItem("状态")
        );
    filter_list->setColumnWidth(0, 30);
    filter_list->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    filter_list->setColumnWidth(1, 175);
    filter_list->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    filter_list->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    filter_list->verticalHeader()->setVisible(false);
    stats->clear();
    stats->verticalHeader()->setVisible(false);
    stats->setWordWrap(true);
    stats->setEditTriggers(QAbstractItemView::NoEditTriggers);
    stats->insertColumn(stats->columnCount());
    stats->setHorizontalHeaderItem(
        stats->columnCount()-1,
        new QTableWidgetItem("No.")
        );
    stats->insertColumn(stats->columnCount());
    stats->setHorizontalHeaderItem(
        stats->columnCount()-1,
        new QTableWidgetItem("时间")
        );
    stats->insertColumn(stats->columnCount());
    stats->setHorizontalHeaderItem(
        stats->columnCount()-1,
        new QTableWidgetItem("消息")
        );
    stats->setColumnWidth(0, 30);
    stats->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    stats->setColumnWidth(1, 175);
    stats->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    stats->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    center->setStyleSheet("background-color: #FFFFFF");
    //右栏配置
    QLabel* right_title = new QLabel("操作",this);
    right_title->setFixedSize(50,15);
    right_group = new QGroupBox(this);
    right_filter = new QGroupBox(this);
    right_layout->addWidget(right_title);
    right_layout->addWidget(right_group);
    right_layout->addWidget(right_filter);
    right->setLayout(right_layout);
    right->setStyleSheet("background-color: #FFFFFF");
    right->setFrameStyle(QFrame::WinPanel | QFrame::Sunken);
    right->setLineWidth(5);
    right_group->setEnabled(false);
    right_filter->setEnabled(false);
    new_filter->setIcon(QIcon(":/resources/filter.png"));
    start_stop->setIcon(QIcon(":/resources/enable.png"));
    // run_once->setIcon(QIcon(":/resources/force_run.png"));
    change_interval->setIcon(QIcon(":/resources/edit.png"));
    grename->setIcon(QIcon(":/resources/edit.png"));
    gdelete->setIcon(QIcon(":/resources/delete.png"));
    enable_disable->setIcon(QIcon(":/resources/enable.png"));
    edit->setIcon(QIcon(":/resources/edit.png"));
    frename->setIcon(QIcon(":/resources/edit.png"));
    fdelete->setIcon(QIcon(":/resources/delete.png"));
    right_group_layout->addWidget(group_actions);
    right_filter_layout->addWidget(filter_actions);
    right_group->setLayout(right_group_layout);
    right_filter->setLayout(right_filter_layout);
    //splitter配置
    splitter->setHandleWidth(5);
    splitter->setOpaqueResize(true);
    splitter->addWidget(left);
    splitter->addWidget(center);
    splitter->addWidget(right);
    splitter->setSizes({1,3,1});
    main_layout->addWidget(splitter);
    ui->centralwidget->setLayout(main_layout);
    //状态栏配置
    permanent->setStyleSheet("color: pink");
    ui->statusbar->addPermanentWidget(permanent);
    ui->statusbar->addWidget(activated_groups_label);
    reload();
    //左栏事件绑定
    connect(left,&QTreeWidget::itemClicked,this,&MainWindow::show_filters);
    //中栏事件绑定
    connect(filter_list,&QTableWidget::itemClicked,this,&MainWindow::show_filter);
    //右栏事件绑定
    connect(group_actions,&QListWidget::itemClicked,this,&MainWindow::do_group_actions);
    connect(filter_actions,&QListWidget::itemClicked,this,&MainWindow::do_filter_actions);
    //启动时要求更新凭据
    if (!have_cred){
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("初始化凭据");
        msgBox.setTextFormat(Qt::RichText);
        msgBox.setText("你还没有设置过凭据，请设置凭据。凭据的获取请参考<br/><a href='https://nemo2011.github.io/bilibili-api/#/get-credential'>这里</a>并根据自己使用的浏览器操作（其他浏览器操作都大致相同）。");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        emit(actionCredential->triggered());
    }else {
        checkCred();
    }
    //定时检查凭据
    credTimer = new QTimer(this);
    credTimer->setSingleShot(false);
    credTimer->setInterval(1200000);
    connect(credTimer,&QTimer::timeout,this,&MainWindow::checkCred);
    credTimer->start();
}

void MainWindow::reload(){
    if (activated_groups_count){
        QMessageBox::warning(this, "提示", "请先停止所有运行中的规则组再更改配置");
        return;
    }
    clear_center();
    qDeleteAll(gList);
    gList.clear();
    {
        QSqlDatabase db;
        db = QSqlDatabase::addDatabase("QSQLITE","reload");
        db.setDatabaseName(DB_PATH);
        db.open();
        QSqlQuery query(db);
        query.exec("CREATE TABLE IF NOT EXISTS groups(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,group_name TEXT UNIQUE NOT NULL,interval INTEGER NOT NULL)");
        if(!query.exec("SELECT group_name, interval FROM groups")) QMessageBox::critical(this,"错误","刷新配置时出现数据库错误：" + query.lastError().text());
        while (query.next()) {
            QString name = query.value("group_name").toString();
            qint64 interval = query.value("interval").toLongLong();
            filter_group* g = new filter_group(DB_PATH,name,interval,this);
            gList.push_back(g);
            g = nullptr;
        }
        query.clear();
        db.close();
    }
    QSqlDatabase::removeDatabase("reload");
    left->clear();
    QTreeWidgetItem* root = new QTreeWidgetItem();
    root->setIcon(0,QIcon(":/resources/root.png"));
    root->setText(0,"NCWY");
    left->addTopLevelItem(root);
    for (filter_group* group : gList){
        QTreeWidgetItem* item = new QTreeWidgetItem(root);
        item->setText(0,group->getName());
        item->setIcon(0,QIcon(":/resources/group.png"));
        for (filter* fil : group->getFilterList()){
            connect(fil,&filter::needRefresh,this,&MainWindow::refreshFilter);
        }
    }
    left->expandAll();
}

void MainWindow::clear_center(){
    current_group = nullptr;
    current_filter = nullptr;
    right_filter->setTitle("");
    right_group->setTitle("");
    right_filter->setEnabled(false);
    right_group->setEnabled(false);
    filter_list->setRowCount(0);
    stats->setRowCount(0);
    create_time->setText("");
    total_scan->setText("");
    total_op->setText("");
    success_op->setText("");
    prev_scan_time->setText("");
    next_scan_time->setText("");
}

void MainWindow::clear_bottom(){
    current_filter = nullptr;
    right_filter->setTitle("");
    right_filter->setEnabled(false);
    stats->setRowCount(0);
    create_time->setText("");
    total_scan->setText("");
    total_op->setText("");
    success_op->setText("");
    prev_scan_time->setText("");
    next_scan_time->setText("");
}

void MainWindow::show_filters(QTreeWidgetItem* item){
    QString name = item->text(0);
    auto p_target_group = std::find_if(
        gList.begin(),
        gList.end(),
        [name](const filter_group* p) {
            if (p){
                return p->getName() == name;
            }else {
                return false;
            }
        }
        );
    if (p_target_group != gList.end()) {
        clear_center();
        auto target_group = *p_target_group;
        current_group = target_group;
        right_group->setTitle(current_group->getName());
        right_group->setEnabled(true);
        for (auto fil : target_group->getFilterList()){
            int new_row = filter_list->rowCount();
            filter_list->insertRow(new_row);
            QTableWidgetItem* name_item = new QTableWidgetItem(fil->getName());
            name_item->setIcon(QIcon(":/resources/filter.png"));
            QTableWidgetItem* id_item = new QTableWidgetItem(QString::number(new_row + 1));
            id_item->setFlags(id_item->flags() & ~Qt::ItemIsEnabled);
            QTableWidgetItem* stat_item = new QTableWidgetItem((fil->getEnabled())? "已启用":"已禁用");
            stat_item->setFlags(stat_item->flags() & ~Qt::ItemIsEnabled);
            filter_list->setItem(new_row,0,id_item);
            filter_list->setItem(new_row,1,name_item);
            filter_list->setItem(new_row,2,stat_item);
        }
    } else {
        return;
    }
}

void MainWindow::show_filter(QTableWidgetItem* item){
    QString name = item->text();
    if (current_group){
        auto target_filter = std::find_if(current_group->getFilterList().begin(),current_group->getFilterList().end(),[name](const filter* p) {
                if (p){
                    return p->getName() == name;
                }else {
                    return false;
                }
            });
        if (target_filter != current_group->getFilterList().end()) {
            clear_bottom();
            current_filter = *target_filter;
            right_filter->setTitle(current_filter->getName());
            right_filter->setEnabled(true);
            for (auto& log : current_filter->getLogsList()){
                int new_row = stats->rowCount();
                stats->insertRow(new_row);
                stats->setItem(new_row,0,new QTableWidgetItem(QString::number(new_row + 1)));
                int pos = log.indexOf("L");
                int time;
                QString text;
                if (pos != -1) {
                    time = log.left(pos).toInt();
                    text = log.mid(pos + 1);
                } else {
                    time = 0;
                    text = log;
                }
                QDateTime date =  QDateTime::fromSecsSinceEpoch(time);
                stats->setItem(new_row,1,new QTableWidgetItem(date.toString("yyyy-MM-dd HH:mm:ss")));
                QTableWidgetItem* text_item = new QTableWidgetItem(text);
                stats->setItem(new_row,2,text_item);
            }
            create_time->setText(QDateTime::fromSecsSinceEpoch(current_filter->getCreateTime()).toString("yyyy-MM-dd HH:mm:ss"));
            total_scan->setText(QString::number(current_filter->total_scan));
            total_op->setText(QString::number(current_filter->total_op));
            success_op->setText(QString::number(current_filter->success_op));
            prev_scan_time->setText(QDateTime::fromSecsSinceEpoch(current_filter->prev_scan_time).toString("yyyy-MM-dd HH:mm:ss"));
            next_scan_time->setText(QDateTime::fromSecsSinceEpoch(current_filter->next_scan_time).toString("yyyy-MM-dd HH:mm:ss"));
            stats->resizeRowsToContents();
        } else {
            return;
        }
    }
}

void MainWindow::do_group_actions(QListWidgetItem* item){
    item->setSelected(false);
    if (item->text() == "新建规则"){
        CreateFilterWindow* create = new CreateFilterWindow(this);
        connect(create,&CreateFilterWindow::accepted,this,&MainWindow::onCreateFilterWindowAccepted);
        connect(create,&CreateFilterWindow::rejected,[=]{
            centralWidget()->setEnabled(true);
        });
        create->setWindowFlags(Qt::Window);
        create->setAttribute(Qt::WA_DeleteOnClose,true);
        create->show();
        centralWidget()->setEnabled(false);
    }else if(item->text() == "启动/停止"){
        if (current_group->is_running){
            current_group->is_running = false;
            QList<Executer*> toDelete = current_group->findChildren<Executer*>();
            for (Executer* exe : toDelete) {
                connect(exe, &Executer::finished, exe, &QObject::deleteLater);
                exe->stop();
            }
            QList<QTimer*> timersToDelete = current_group->findChildren<QTimer*>();
            for (QTimer* t : timersToDelete) {
                t->stop();
                t->deleteLater();
            }
            left->currentItem()->setForeground(0,QBrush(Qt::black));
            --activated_groups_count;
            if (activated_groups_count == 0){
                activated_groups_label->setText("就绪");
            }else {
                activated_groups_label->setText(QString::number(activated_groups_count) + "个规则组运行中");
            }
        }else {
            if (current_group->getInterval()){
                current_group->is_running = true;
                Executer* exec = new Executer(current_group,current_group);
                exec->start();
                QTimer* timer = new QTimer(current_group);
                timer->setSingleShot(false);
                auto item = left->currentItem();
                filter_group* g = current_group;
                timer->setInterval(60000 * current_group->getInterval());
                connect(timer,&QTimer::timeout,[=]{
                    QList<Executer*> toDelete = g->findChildren<Executer*>();
                    for (Executer* exe : toDelete) {
                        connect(exe, &Executer::finished, exe, &QObject::deleteLater);
                        exe->stop();
                    }
                    Executer* texec = new Executer(g,g);
                    texec->start();
                });
                timer->start();
                item->setForeground(0,QBrush(Qt::green));
                ++activated_groups_count;
                activated_groups_label->setText(QString::number(activated_groups_count) + "个规则组运行中");
            }else {
                Executer* exec = new Executer(current_group,current_group);
                exec->start();
                QTimer* timer = new QTimer(current_group);
                timer->setSingleShot(true);
                filter_group* g = current_group;
                timer->setInterval(60000);
                connect(timer,&QTimer::timeout,[=]{
                    QList<Executer*> toDelete = g->findChildren<Executer*>();
                    for (Executer* exe : toDelete) {
                        connect(exe, &Executer::finished, exe, &QObject::deleteLater);
                        exe->stop();
                    }
                });
                timer->start();
            }
        }
    }else if(item->text() == "立即执行一次"){
        //此功能已废弃
    }else if(item->text() == "更改执行间隔"){
        if (activated_groups_count){
            QMessageBox::warning(this, "提示", "请先停止所有运行中的规则组再更改配置");
            return;
        }
        bool ok = false;
        qint64 interval = QInputDialog::getInt(
            this,
            current_group->getName(),
            "每次执行的间隔（分钟，0表示从不自动执行）：",
            current_group->getInterval(),
            0,
            35791,
            1,
            &ok
            );
        if (ok){
            try{
                current_group->setInterval(interval);
                {
                    QSqlDatabase db;
                    db = QSqlDatabase::addDatabase("QSQLITE","current_group");
                    db.setDatabaseName(DB_PATH);
                    db.open();
                    QSqlQuery query(db);
                    query.exec("CREATE TABLE IF NOT EXISTS groups(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,group_name TEXT UNIQUE NOT NULL,interval INTEGER NOT NULL)");
                    query.exec("UPDATE groups SET interval = " + QString::number(current_group->getInterval()) + " WHERE name = '" + current_group->getName() + "'");
                    query.clear();
                    db.close();
                }
                QSqlDatabase::removeDatabase("current_group");
                reload();
            }catch (std::invalid_argument e){
                QMessageBox::warning(this, "提示", e.what());
            }
        }
    }else if(item->text() == "重命名"){
        if (activated_groups_count){
            QMessageBox::warning(this, "提示", "请先停止所有运行中的规则组再更改配置");
            return;
        }
        bool ok = false;
        QString old_name = current_group->getName();
        QString name = QInputDialog::getText(
            this,
            old_name,
            "规则组名称：",
            QLineEdit::Normal,
            "",
            &ok
            );
        if (ok){
            for (filter_group* g : gList){
                if (g->getName() == name && current_group->getName() != name){
                    QMessageBox::warning(this,"重命名规则组","该规则组名称已存在");
                    return;
                }
            }
            try{
                current_group->setName(name);
                {
                    QSqlDatabase db;             
                    db = QSqlDatabase::addDatabase("QSQLITE","current_group");
                    db.setDatabaseName(DB_PATH);
                    db.open();
                    QSqlQuery query(db);
                    query.exec("PRAGMA foreign_keys = ON");
                    query.exec("CREATE TABLE IF NOT EXISTS groups(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,group_name TEXT UNIQUE NOT NULL,interval INTEGER NOT NULL)");
                    query.exec("UPDATE groups SET group_name = '" + name + "' WHERE group_name = '" + old_name + "'");
                    query.exec("ALTER TABLE " + old_name + " RENAME TO " + name);
                    query.exec("ALTER TABLE " + old_name + "_up_is RENAME TO " + name + "_up_is");
                    query.exec("ALTER TABLE " + old_name + "_up_is_not RENAME TO " + name + "_up_is_not");
                    query.exec("ALTER TABLE " + old_name + "_contains RENAME TO " + name + "_contains");
                    query.exec("ALTER TABLE " + old_name + "_not_contains RENAME TO " + name + "_not_contains");
                    query.exec("ALTER TABLE " + old_name + "_logs RENAME TO " + name + "_logs");
                    query.exec("ALTER TABLE " + old_name + "_appealed_videos RENAME TO " + name + "_appealed_videos");
                    query.clear();
                    db.close();
                }
                QSqlDatabase::removeDatabase("current_group");
                reload();
            }catch (std::invalid_argument e){
                QMessageBox::warning(this, "提示", e.what());
            }
        }
    }else if(item->text() == "删除"){
        if (activated_groups_count){
            QMessageBox::warning(this, "提示", "请先停止所有运行中的规则组再更改配置");
            return;
        }
        {
            QString name = current_group->getName();
            QSqlDatabase db;
            db = QSqlDatabase::addDatabase("QSQLITE","delete_group");
            db.setDatabaseName(DB_PATH);
            db.open();
            QSqlQuery query(db);
            query.exec("CREATE TABLE IF NOT EXISTS groups(id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,group_name TEXT UNIQUE NOT NULL,interval INTEGER NOT NULL)");
            query.exec("DELETE FROM groups WHERE group_name = '" + name + "'");
            query.exec("DROP TABLE IF EXISTS " + name + "_appealed_videos");
            query.exec("DROP TABLE IF EXISTS " + name + "_up_is");
            query.exec("DROP TABLE IF EXISTS " + name + "_up_is_not");
            query.exec("DROP TABLE IF EXISTS " + name + "_contains");
            query.exec("DROP TABLE IF EXISTS " + name + "_not_contains");
            query.exec("DROP TABLE IF EXISTS " + name + "_logs");
            query.exec("DROP TABLE IF EXISTS " + name);
            query.clear();
            db.close();
        }
        QSqlDatabase::removeDatabase("delete_group");
        reload();
    }
}

void MainWindow::do_filter_actions(QListWidgetItem* item){
    item->setSelected(false);
    if (item->text() == "启用/禁用"){
        current_filter->setEnabled(current_filter->getEnabled()? false:true);
        for (int row = 0; row < filter_list->rowCount(); ++row)
        {
            QTableWidgetItem* current_item = filter_list->item(row, 1);
            if (current_item && current_item->text() == current_filter->getName())
            {
                filter_list->item(row,2)->setText(current_filter->getEnabled()? "已启用":"已禁用");
            }
        }
        current_group->writeConfig();
    }else if(item->text() == "编辑"){
        CreateFilterWindow* create = new CreateFilterWindow(current_filter->getName(),current_filter->getBefore() != -1,current_filter->getBefore(),current_filter->getAfter() != -1,current_filter->getAfter(),current_filter->getUpIsList().join("\n"),current_filter->getUpIsNotList().join("\n"),current_filter->getContainsList().join("\n"),current_filter->getNotContainsList().join("\n"),current_filter->atype,current_filter->abvid,current_filter->areason,this);
        connect(create,&CreateFilterWindow::accepted,this,&MainWindow::onEditFilterAccepted);
        connect(create,&CreateFilterWindow::rejected,[=]{
            centralWidget()->setEnabled(true);
        });
        create->setWindowFlags(Qt::Window);
        create->setAttribute(Qt::WA_DeleteOnClose,true);
        create->show();
        centralWidget()->setEnabled(false);
    }else if(item->text() == "重命名"){
        bool ok = false;
        QString old_name = current_filter->getName();
        QString name = QInputDialog::getText(
            this,
            old_name,
            "规则名称：",
            QLineEdit::Normal,
            "",
            &ok
            );
        if (ok){
            for (filter* fil : current_group->getFilterList()){
                if (fil->getName() == name && current_filter->getName() != name){
                    QMessageBox::warning(this,"重命名规则","该规则名称已存在");
                    return;
                }
            }
            if (name.trimmed() == ""){
                QMessageBox::warning(this,"重命名规则","规则名称不能为空");
            }else if(name.contains(QRegularExpression("\\s"))){
                QMessageBox::warning(this,"重命名规则","规则名称不能包含空格，制表符，换行符");
            }else if (name.at(0).isDigit()){
                QMessageBox::warning(this,"重命名规则","规则名称不能以数字开头");
            }else try{
                current_filter->setName(name);
                {
                    QSqlDatabase db;
                    db = QSqlDatabase::addDatabase("QSQLITE","rename_filter");
                    db.setDatabaseName(DB_PATH);
                    db.open();
                    QSqlQuery query(db);
                    query.exec("UPDATE " + current_group->getName() + " SET name = '" + name + "' WHERE name = '" + old_name + "'");
                    query.clear();
                    db.close();
                }
                QSqlDatabase::removeDatabase("rename_filter");
                show_filters(left->currentItem());
                for (int row = 0; row < filter_list->rowCount(); ++row) {
                    QTableWidgetItem* item1 = filter_list->item(row, 1);
                    if (item1 && item1->text() == name) {
                        filter_list->setCurrentItem(item1);
                        show_filter(item1);
                        break;
                    }
                }

            }catch (std::invalid_argument e){
                QMessageBox::warning(this, "提示", e.what());
            }
        }
    }else if(item->text() == "删除"){
        QString name = current_filter->getName();
        for (int row = 0; row < filter_list->rowCount(); ++row)
        {
            QTableWidgetItem* current_item = filter_list->item(row, 1);
            if (current_item && current_item->text() == name)
            {
                filter_list->removeRow(row);
                break;
            }
        }
        {
            QSqlDatabase db;
            db = QSqlDatabase::addDatabase("QSQLITE","delete_filter");
            db.setDatabaseName(DB_PATH);
            db.open();
            QSqlQuery query(db);
            query.exec("PRAGMA foreign_keys = ON");
            query.exec("DELETE FROM " + current_group->getName() + " WHERE name = '" + current_filter->getName() + "'");
            query.clear();
            db.close();
        }
        current_group->deleteFilter(current_filter);
        current_filter = nullptr;
        clear_bottom();
        show_filters(left->currentItem());
        QSqlDatabase::removeDatabase("delete_filter");
    }
}

void MainWindow::getCred(){
    CredDiag dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString sessdata = dialog.getSessdata();
        QString bili_jct = dialog.getBiliJct();
        QString buvid3 = dialog.getBuvid3();
        QString dedeuserid = dialog.getDedeuserid();
        QString ac_time_value = dialog.getAcTimeValue();
        {
            QByteArray buffer = {};
            buffer = sessdata.toLatin1().constData();
            std::strcpy(cred.SESSDATA, buffer);
            buffer = bili_jct.toLatin1().constData();
            std::strcpy(cred.bili_jct, buffer);
            buffer = buvid3.toLatin1().constData();
            std::strcpy(cred.buvid3, buffer);
            buffer = dedeuserid.toLatin1().constData();
            std::strcpy(cred.dedeuserid, buffer);
            buffer = ac_time_value.toLatin1().constData();
            std::strcpy(cred.ac_time_value, buffer);
            buffer = {};
        }
        std::ofstream fout("./key",std::ios::binary);
        if (fout.is_open()){
            fout.write(reinterpret_cast<const char*>(&cred), sizeof(cred));
            fout.close();
        }else {
            exit(EXIT_FAILURE);
        }
        checkCred();
        return;
    }
}

void MainWindow::checkCred(){
    PyWorker worker(nullptr);
    QStringList args = {"-s",cred.SESSDATA,"-b",cred.bili_jct,"-v",cred.buvid3,"-d",cred.dedeuserid,"-a",cred.ac_time_value};
    worker.execute("./utilities/check.py",args);
    if (!worker.isSuccess()){
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("更新凭据");
        msgBox.setTextFormat(Qt::RichText);
        msgBox.setText("无效的凭据，请立即更新凭据。凭据的获取请参考<br/><a href='https://nemo2011.github.io/bilibili-api/#/get-credential'>这里</a>并根据自己使用的浏览器操作（其他浏览器操作都大致相同）。");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        getCred();
    }
    return;
}

void MainWindow::onCreateFilterWindowAccepted(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason){
    int id = 0;
    if (!current_group->getFilterList().isEmpty()){
        filter* last_fil = current_group->getFilterList().last();
        id = last_fil->getId() + 1;
    }else {
        id = 1;
    }
    for (filter* fil : current_group->getFilterList()){
        if (fil->getName() == name){
            QMessageBox::warning(this,"新建规则","该规则名称已存在");
            return;
        }
    }
    filter* fil = new filter(id,before,after,this);
    if (!is_before){
        fil->setBefore(-1);
    }
    if (!is_after){
        fil->setAfter(-1);
    }
    QStringList up_is_list = {};
    QStringList up_is_not_list = {};
    QStringList contains_list = {};
    QStringList not_contains_list = {};
    if (!up_is.isEmpty()) {
        if (!up_is.contains('\n')){
            up_is_list = up_is.split('\n', Qt::SkipEmptyParts);
        }else {
            up_is_list.push_back(up_is);
        }
    }
    if (!up_is_not.isEmpty()) {
        if (!up_is_not.contains('\n')){
            up_is_not_list = up_is_not.split('\n', Qt::SkipEmptyParts);
        }else {
            up_is_not_list.push_back(up_is_not);
        }
    }
    if (!contains.isEmpty()) {
        if (!contains.contains('\n')){
            contains_list = contains.split('\n', Qt::SkipEmptyParts);
        }else {
            contains_list.push_back(contains);
        }
    }
    if (!not_contains.isEmpty()) {
        if (!not_contains.contains('\n')){
            not_contains_list = not_contains.split('\n', Qt::SkipEmptyParts);
        }else {
            not_contains_list.push_back(not_contains);
        }
    }
    for (QString up : up_is_list){
        fil->addUpIs(up);
    }
    for (QString up : up_is_not_list){
        fil->addUpIsNot(up);
    }
    for (QString str : contains_list){
        fil->addContains(str);
    }
    for (QString str : not_contains_list){
        fil->addNotContains(str);
    }
    fil->setName(name);
    fil->atype = atype;
    fil->areason = areason;
    fil->abvid = abvid;
    fil->setCreateTime(std::time(0));
    current_group->addFilter(fil);
    current_group->writeConfig();
    show_filters(left->currentItem());
    int last_row = filter_list->rowCount() - 1;
    QTableWidgetItem* item = filter_list->item(last_row, 1);
    filter_list->setCurrentItem(item);
    show_filter(item);
    centralWidget()->setEnabled(true);
}

void MainWindow::onEditFilterAccepted(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason){
    int id = current_filter->getId();
    for (filter* fil : current_group->getFilterList()){
        if (fil->getName() == name && current_filter->getName() != name){
            QMessageBox::warning(this,"编辑规则","该规则名称已存在");
            centralWidget()->setEnabled(true);
            return;
        }
    }
    current_filter->setBefore(before);
    current_filter->setAfter(after);
    if (!is_before){
        current_filter->setBefore(-1);
    }
    if (!is_after){
        current_filter->setAfter(-1);
    }
    QStringList up_is_list = {};
    QStringList up_is_not_list = {};
    QStringList contains_list = {};
    QStringList not_contains_list = {};
    if (!up_is.isEmpty()) {
        if (!up_is.contains('\n')){
            up_is_list = up_is.split('\n', Qt::SkipEmptyParts);
        }else {
            up_is_list.push_back(up_is);
        }
    }
    if (!up_is_not.isEmpty()) {
        if (!up_is_not.contains('\n')){
            up_is_not_list = up_is_not.split('\n', Qt::SkipEmptyParts);
        }else {
            up_is_not_list.push_back(up_is_not);
        }
    }
    if (!contains.isEmpty()) {
        if (!contains.contains('\n')){
            contains_list = contains.split('\n', Qt::SkipEmptyParts);
        }else {
            contains_list.push_back(contains);
        }
    }
    if (!not_contains.isEmpty()) {
        if (!not_contains.contains('\n')){
            not_contains_list = not_contains.split('\n', Qt::SkipEmptyParts);
        }else {
            not_contains_list.push_back(not_contains);
        }
    }
    current_filter->clearSpecialRules();
    for (QString up : up_is_list){
        current_filter->addUpIs(up);
    }
    for (QString up : up_is_not_list){
        current_filter->addUpIsNot(up);
    }
    for (QString str : contains_list){
        current_filter->addContains(str);
    }
    for (QString str : not_contains_list){
        current_filter->addNotContains(str);
    }
    current_filter->setName(name);
    current_filter->atype = atype;
    current_filter->areason = areason;
    current_filter->abvid = abvid;
    current_group->writeConfig();
    show_filters(left->currentItem());
    for (int row = 0; row < filter_list->rowCount(); ++row) {
        QTableWidgetItem* item1 = filter_list->item(row, 1);
        if (item1 && item1->text() == name) {
            filter_list->setCurrentItem(item1);
            show_filter(item1);
            break;
        }
    }
    centralWidget()->setEnabled(true);
}

void MainWindow::refreshFilter(){
    show_filter(filter_list->currentItem());
}

MainWindow::~MainWindow()
{
    delete ui;
}
