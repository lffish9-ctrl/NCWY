#include "CredDiag.h"

CredDiag::CredDiag(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("更新凭据");
    setWindowFlags(Qt::Window | Qt::WindowTitleHint);
    sessdata = new QLineEdit(this);
    sessdata->setMaxLength(499);
    bili_jct = new QLineEdit(this);
    bili_jct->setMaxLength(99);
    buvid3 = new QLineEdit(this);
    buvid3->setMaxLength(99);
    dedeuserid = new QLineEdit(this);
    dedeuserid->setMaxLength(29);
    ac_time_value = new QLineEdit(this);
    ac_time_value->setMaxLength(49);
    main_layout = new QVBoxLayout();
    layout = new QFormLayout();
    layout->addRow("SESSDATA:", sessdata);
    layout->addRow("bili_jct:", bili_jct);
    layout->addRow("buvid3:", buvid3);
    layout->addRow("dedeuserid", dedeuserid);
    layout->addRow("ac_time_value", ac_time_value);
    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    main_layout->addLayout(layout);
    main_layout->addWidget(buttonBox);
    setLayout(main_layout);
}

const QString CredDiag::getSessdata() const{
    return sessdata->text();
}

const QString CredDiag::getBiliJct() const{
    return bili_jct->text();
}

const QString CredDiag::getBuvid3() const{
    return buvid3->text();
}

const QString CredDiag::getDedeuserid() const{
    return dedeuserid->text();
}

const QString CredDiag::getAcTimeValue() const{
    return ac_time_value->text();
}
