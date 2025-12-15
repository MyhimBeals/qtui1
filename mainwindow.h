#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
// 可选：如果需要实现「关闭主窗口返回登录界面」，新增头文件
#include <QCloseEvent>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

protected:
    // 可选：重写关闭事件，实现「关闭主窗口回到登录界面」
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H // 你原代码中此句位置错误，已修正
