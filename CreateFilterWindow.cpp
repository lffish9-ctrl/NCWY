#include "CreateFilterWindow.h"

CreateFilterWindow::CreateFilterWindow(QWidget *parent)
    : QWidget{parent}
{
    setWindowTitle("编辑规则");
    setFixedSize(1024,768);
    layout = new QVBoxLayout();
    layout2 = new QVBoxLayout();
    fixed_layout = new QHBoxLayout();
    appeal_type_label = new QLabel("举报类型：",this);
    appeal_reason_label = new QLabel("举报理由：",this);
    is_before = new QCheckBox("设置发布时间上界");
    is_after = new QCheckBox("设置发布时间下界");
    before_label = new QLabel("筛选该日期前发布的视频：",this);
    after_label = new QLabel("筛选该日期后发布的视频：",this);
    up_is_label = new QLabel("筛选以下UP主发布的视频（填写UID，一行一个，无需加“uid”前缀）：",this);
    up_is_not_label = new QLabel("忽略以下UP主发布的视频（填写UID，一行一个，无需加“uid”前缀）：",this);
    contains_label = new QLabel("筛选含有以下关键词的视频（一行一个，全词匹配，只有包含全部指定词的视频会被选定）：",this);
    not_contains_label = new QLabel("忽略含有以下关键词的视频（一行一个，全词匹配，只有包含全部指定词的视频会被选定）：",this);
    appeal_type = new QComboBox(this);
    appeal_type->addItems({"违法违禁","色情","低俗","赌博诈骗","血腥暴力","人身攻击","与站内其他视频撞车","青少年不良信息","不良封面/标题","涉政谣言","涉社会事件谣言","虚假不实消息","其他","引战","不能参加充电","转载/自制类型错误","违规推广","其他不规范行为","危险行为","其他","企业商誉侵权","侵权申诉","盗搬稿件-路人举报","观感不适","违法信息外链"});
    before = new QCalendarWidget(this);
    after = new QCalendarWidget(this);
    up_is = new QTextEdit(this);
    up_is->setPlaceholderText("留空表示不作要求");
    up_is_not = new QTextEdit(this);
    up_is_not->setPlaceholderText("留空表示不作要求");
    contains = new QTextEdit(this);
    contains->setPlaceholderText("必填");
    not_contains = new QTextEdit(this);
    not_contains->setPlaceholderText("留空表示不作要求");
    bvid = new QLineEdit(this);
    appeal_reason = new QTextEdit(this);
    name = new QLineEdit(this);
    name->setPlaceholderText("规则名称");
    appeal_reason->setPlaceholderText("必填");
    bvid->setPlaceholderText("相关视频BV号（包含“BV”）");
    before->setFirstDayOfWeek(Qt::Sunday);
    after->setFirstDayOfWeek(Qt::Sunday);
    before->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    after->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    btns_layout = new QHBoxLayout();
    btns_layout->addStretch(1);
    ok_btn = new QPushButton("确定",this);
    cancel_btn = new QPushButton("取消",this);
    before->setEnabled(false);
    after->setEnabled(false);
    bvid->setEnabled(false);
    btns_layout->addWidget(ok_btn);
    btns_layout->addWidget(cancel_btn);
    layout->addWidget(name);
    layout->addWidget(is_before);
    layout->addWidget(before_label);
    layout->addWidget(before);
    layout->addWidget(is_after);
    layout->addWidget(after_label);
    layout->addWidget(after);
    layout2->addWidget(up_is_label);
    layout2->addWidget(this->up_is);
    layout2->addWidget(up_is_not_label);
    layout2->addWidget(this->up_is_not);
    layout2->addWidget(contains_label);
    layout2->addWidget(this->contains);
    layout2->addWidget(not_contains_label);
    layout2->addWidget(this->not_contains);
    layout2->addWidget(appeal_type_label);
    layout2->addWidget(appeal_type);
    layout2->addWidget(appeal_reason_label);
    layout2->addWidget(bvid);
    layout2->addWidget(appeal_reason);
    layout2->addLayout(btns_layout);
    fixed_layout->addLayout(layout);
    fixed_layout->addLayout(layout2);
    setLayout(fixed_layout);
    move (100,50);
    connect(is_before,&QCheckBox::checkStateChanged,[=]{
        before->setEnabled(is_before->isChecked());
    });
    connect(is_after,&QCheckBox::checkStateChanged,[=]{
        after->setEnabled(is_after->isChecked());
    });
    connect(ok_btn,&QPushButton::clicked,[=]{
        if (name->text().trimmed() == ""){
            QMessageBox::warning(this,"编辑规则","规则名称不能为空");
        }else if (appeal_reason->toPlainText().trimmed() == ""){
            QMessageBox::warning(this,"编辑规则","举报理由不能为空");
        }else if(name->text().contains(QRegularExpression("\\s"))){
            QMessageBox::warning(this,"编辑规则","规则名称不能包含空格，制表符，换行符");
        }else if(name->text().at(0).isDigit()){
            QMessageBox::warning(this,"编辑规则","规则名称不能以数字开头");
        }else if(this->contains->toPlainText() == "" || this->contains->toPlainText().contains(QRegularExpression("\\s"))){
            QMessageBox::warning(this,"编辑规则","请至少填写一个关键词");
        }else {
            is_accepted = true;
            this->close();
        }
    });
    connect(cancel_btn,&QPushButton::clicked,[=]{
        this->close();
    });
    connect(this->appeal_type, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [=](int index){
                if (index == 6 || index == 15){
                    this->bvid->setEnabled(true);
                }else {
                    this->bvid->setEnabled(false);
                    this->bvid->clear();
                }
            });
}

CreateFilterWindow::CreateFilterWindow(QString name,const bool is_before,const int before,const bool is_after,const int after,const QString up_is,const QString up_is_not,const QString contains,const QString not_contains,const app_type atype,const QString abvid,const QString areason,QWidget* parent)
    : QWidget{parent}
{
    setWindowTitle("编辑规则");
    setFixedSize(1024,768);
    layout = new QVBoxLayout();
    appeal_type_label = new QLabel("举报类型：",this);
    appeal_reason_label = new QLabel("举报理由：",this);
    this->is_before = new QCheckBox("设置发布时间上界");
    this->is_after = new QCheckBox("设置发布时间下界");
    before_label = new QLabel("筛选该日期前发布的视频：",this);
    after_label = new QLabel("筛选该日期后发布的视频：",this);
    up_is_label = new QLabel("筛选以下UP主发布的视频（填写UID，一行一个，无需加“uid”前缀）：",this);
    up_is_not_label = new QLabel("忽略以下UP主发布的视频（填写UID，一行一个，无需加“uid”前缀）：",this);
    contains_label = new QLabel("筛选含有以下关键词的视频（一行一个，全词匹配，只有包含全部指定词的视频会被选定）：",this);
    not_contains_label = new QLabel("忽略含有以下关键词的视频（一行一个，全词匹配，只有包含全部指定词的视频会被选定）：",this);
    appeal_type = new QComboBox(this);
    appeal_type->addItems({"违法违禁","色情","低俗","赌博诈骗","血腥暴力","人身攻击","与站内其他视频撞车","青少年不良信息","不良封面/标题","涉政谣言","涉社会事件谣言","虚假不实消息","其他","引战","不能参加充电","转载/自制类型错误","违规推广","其他不规范行为","危险行为","其他","企业商誉侵权","侵权申诉","盗搬稿件-路人举报","观感不适","违法信息外链"});
    this->before = new QCalendarWidget(this);
    this->after = new QCalendarWidget(this);
    this->up_is = new QTextEdit(this);
    this->up_is->setPlaceholderText("留空表示不作要求");
    this->up_is_not = new QTextEdit(this);
    this->up_is_not->setPlaceholderText("留空表示不作要求");
    this->contains = new QTextEdit(this);
    this->contains->setPlaceholderText("必填");
    this->not_contains = new QTextEdit(this);
    this->not_contains->setPlaceholderText("留空表示不作要求");
    bvid = new QLineEdit(this);
    appeal_reason = new QTextEdit(this);
    this->name = new QLineEdit(this);
    layout2 = new QVBoxLayout();
    fixed_layout = new QHBoxLayout();
    this->name->setPlaceholderText("规则名称");
    appeal_reason->setPlaceholderText("必填");
    bvid->setPlaceholderText("相关视频BV号（包含“BV”）");
    this->before->setFirstDayOfWeek(Qt::Sunday);
    this->after->setFirstDayOfWeek(Qt::Sunday);
    this->before->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    this->after->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    btns_layout = new QHBoxLayout();
    btns_layout->addStretch(1);
    ok_btn = new QPushButton("确定",this);
    cancel_btn = new QPushButton("取消",this);
    this->before->setEnabled(false);
    this->after->setEnabled(false);
    bvid->setEnabled(false);
    btns_layout->addWidget(ok_btn);
    btns_layout->addWidget(cancel_btn);
    layout->addWidget(this->name);
    layout->addWidget(this->is_before);
    layout->addWidget(before_label);
    layout->addWidget(this->before);
    layout->addWidget(this->is_after);
    layout->addWidget(after_label);
    layout->addWidget(this->after);
    layout2->addWidget(up_is_label);
    layout2->addWidget(this->up_is);
    layout2->addWidget(up_is_not_label);
    layout2->addWidget(this->up_is_not);
    layout2->addWidget(contains_label);
    layout2->addWidget(this->contains);
    layout2->addWidget(not_contains_label);
    layout2->addWidget(this->not_contains);
    layout2->addWidget(appeal_type_label);
    layout2->addWidget(appeal_type);
    layout2->addWidget(appeal_reason_label);
    layout2->addWidget(bvid);
    layout2->addWidget(appeal_reason);
    layout2->addLayout(btns_layout);
    fixed_layout->addLayout(layout);
    fixed_layout->addLayout(layout2);
    setLayout(fixed_layout);
    move (100,50);
    connect(this->appeal_type, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [=](int index){
                if (index == 6 || index == 15){
                    this->bvid->setEnabled(true);
                }else {
                    this->bvid->setEnabled(false);
                    this->bvid->clear();
                }
            });
    this->name->setText(name);
    this->is_before->setCheckState(is_before? Qt::Checked : Qt::Unchecked);
    this->is_after->setCheckState(is_after? Qt::Checked : Qt::Unchecked);
    this->before->setEnabled(is_before);
    this->after->setEnabled(is_after);
    this->up_is->setText(up_is);
    this->up_is_not->setText(up_is_not);
    this->contains->setText(contains);
    this->not_contains->setText(not_contains);
    this->bvid->setText(abvid);
    this->appeal_reason->setText(areason);
    this->appeal_type->setCurrentIndex(atype);
    QDateTime dt;
    QDate d;
    if (is_before){
        dt = QDateTime::fromSecsSinceEpoch(before);
        d = dt.date();
        this->before->setSelectedDate(d);
    }
    if (is_after){
        dt = QDateTime::fromSecsSinceEpoch(after);
        d = dt.date();
        this->after->setSelectedDate(d);
    }
    connect(this->is_before,&QCheckBox::checkStateChanged,[=]{
        this->before->setEnabled(this->is_before->isChecked());
    });
    connect(this->is_after,&QCheckBox::checkStateChanged,[=]{
        this->after->setEnabled(this->is_after->isChecked());
    });
    connect(ok_btn,&QPushButton::clicked,[=]{
        if (this->name->text().trimmed() == ""){
            QMessageBox::warning(this,"编辑规则","规则名称不能为空");
        }else if (appeal_reason->toPlainText().trimmed() == ""){
            QMessageBox::warning(this,"编辑规则","举报理由不能为空");
        }else if(this->name->text().contains(QRegularExpression("\\s"))){
            QMessageBox::warning(this,"编辑规则","规则名称不能包含空格，制表符，换行符");
        }else if(this->contains->toPlainText() == "" || this->contains->toPlainText().contains(QRegularExpression("\\s"))){
            QMessageBox::warning(this,"编辑规则","请至少填写一个关键词");
        }else {
            is_accepted = true;
            this->close();
        }
    });
    connect(cancel_btn,&QPushButton::clicked,[=]{
        this->close();
    });
}

void CreateFilterWindow::closeEvent(QCloseEvent* event){
    if (is_accepted){
        QDate before_date = before->selectedDate();
        QDate after_date = after->selectedDate();
        QDateTime before_time(before_date, QTime(0, 0, 0), QTimeZone::systemTimeZone());
        QDateTime after_time(after_date, QTime(0, 0, 0), QTimeZone::systemTimeZone());
        int before_stamp = before_time.toSecsSinceEpoch();
        int after_stamp = after_time.toSecsSinceEpoch();
        emit accepted(name->text(),is_before->isChecked(),before_stamp,is_after->isChecked(),after_stamp,up_is->toPlainText(),up_is_not->toPlainText(),contains->toPlainText(),not_contains->toPlainText(),static_cast<app_type>(appeal_type->currentIndex()),bvid->text(),appeal_reason->toPlainText());
    }else {
        emit rejected();
    }
    QWidget::closeEvent(event);
}
