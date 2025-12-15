#include "login.h"
#include "ui_login.h"
#include <QPixmap>
#include <QFile>
#include <QTextStream>
#include <QMessageBox> // 弹窗头文件
#include "mainwindow.h"

login::login(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::login)
{
    ui->setupUi(this);

    // ========== 图片显示逻辑（修正大小写） ==========
    QPixmap pixmap(":/login/350.png"); // 资源文件路径
    if (pixmap.isNull()) {
        ui->label_img->setText("图片加载失败");
    } else {
        ui->label_img->setPixmap(pixmap.scaled(
            ui->label_img->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            ));
        ui->label_img->setAlignment(Qt::AlignCenter);
    }

    // ========== 绑定登录按钮点击事件 ==========
    connect(ui->btn_login, &QPushButton::clicked, this, &login::on_btn_login_clicked);
}

login::~login()
{
    delete ui;
}

// ========== 登录验证槽函数（完整逻辑+弹窗提示） ==========
void login::on_btn_login_clicked()
{
    // 1. 获取用户名/密码（去空格）
    QString username = ui->le_username->text().trimmed();
    QString password = ui->le_password->text().trimmed();

    // 2. 空值校验（弹窗提示）
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名或密码不能为空！");
        return;
    }

    // 3. 读取TXT文件验证账号密码
    QFile file("userinfo.txt"); // TXT文件路径（和exe同目录）
    // 检查文件是否能打开
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "用户数据文件不存在或无法打开！");
        return;
    }

    // 4. 逐行读取TXT并匹配
    QTextStream in(&file);
    bool loginSuccess = false;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue; // 跳过空行

        // 按":"分割（只分1次，避免密码含:）
        QStringList userInfo = line.split(":", Qt::SkipEmptyParts);
        if (userInfo.size() != 2) continue; // 跳过格式错误的行

        QString txtUser = userInfo[0];
        QString txtPwd = userInfo[1];
        // 匹配用户名和密码
        if (txtUser == username && txtPwd == password) {
            loginSuccess = true;
            break;
        }
    }
    file.close(); // 关闭文件

    // 5. 登录结果处理
    if (loginSuccess) {
        // 登录成功：隐藏登录窗口，显示主窗口
        this->hide();
        MainWindow *mainWin = new MainWindow();
        mainWin->show();
    } else {
        // 登录失败：弹窗提示“用户名或密码错误”+清空密码框
        QMessageBox::warning(this, "提示", "用户名或密码错误！");
        ui->le_password->clear(); // 清空密码输入框
    }
}
