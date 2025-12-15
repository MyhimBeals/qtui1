#include <QApplication>
#include "login.h"
// 无需提前包含mainwindow.h，由login窗口验证成功后实例化

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setStyle("Fusion"); // 避免系统样式干扰

    // 仅实例化并显示登录窗口，主窗口由登录验证成功后创建
    login loginWin;
    loginWin.show();

    return a.exec();
}
