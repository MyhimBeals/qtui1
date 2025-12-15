#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QPixmap>
class MainWindow;

namespace Ui {
class login;
}

class login : public QWidget
{
    Q_OBJECT

public:
    explicit login(QWidget *parent = 0);
    ~login();

private slots:
    // 新增：登录按钮点击槽函数
    void on_btn_login_clicked();

private:
    Ui::login *ui;
};

#endif // LOGIN_H
