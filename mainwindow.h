#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
//#include <QStack>
#include <QMap>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QString currentOperand;          // 表示当前正在输入的数字
    QString pendingOperator;         // 保存等待执行的运算符
    bool waitingForNewOperand;       // 标记是否需要开始输入一个新数字

    bool calculate();

protected:
    // --- 重写键盘事件处理函数 ---
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void btnNumsClicked();

    void on_btnPeriod_clicked();

    void on_btnDelet_clicked();

    void on_btnClear_clicked();

    void btnBinaryOperatorClicked();

    void on_btnEquals_clicked();

    void on_btnPercentage_clicked();

    void on_btnInverse_clicked();

    void on_btnSquared_clicked();

    void on_btnSqrt_clicked();

    void on_btnSign_clicked();

    void on_btnCE_clicked();

private:
    Ui::MainWindow *ui;

    void applyStyles();

    QMap<int,QPushButton *> keyToButtonMap;
};
#endif // MAINWINDOW_H
