#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QtMath>
#include<QFile>
#include <QKeyEvent>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

    currentOperand = "0";
    waitingForNewOperand = true;
    pendingOperator = "";

    ui->setupUi(this);
    connect(ui->btnNum0,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum1,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum2,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum3,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum4,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum5,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum6,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum7,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum8,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));
    connect(ui->btnNum9,SIGNAL(clicked()),this,SLOT(btnNumsClicked()));

    connect(ui->btnMulti,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDevide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    // 数字按钮
    ui->btnNum0->setProperty("buttonRole", "number");
    ui->btnNum1->setProperty("buttonRole", "number");
    ui->btnNum2->setProperty("buttonRole", "number");
    ui->btnNum3->setProperty("buttonRole", "number");
    ui->btnNum4->setProperty("buttonRole", "number");
    ui->btnNum5->setProperty("buttonRole", "number");
    ui->btnNum6->setProperty("buttonRole", "number");
    ui->btnNum7->setProperty("buttonRole", "number");
    ui->btnNum8->setProperty("buttonRole", "number");
    ui->btnNum9->setProperty("buttonRole", "number");
    ui->btnPeriod->setProperty("buttonRole", "number");

    // 运算符和功能按钮
    ui->btnPlus->setProperty("buttonRole", "operator");
    ui->btnMinus->setProperty("buttonRole", "operator");
    ui->btnMulti->setProperty("buttonRole", "operator");
    ui->btnDevide->setProperty("buttonRole", "operator");
    ui->btnPercentage->setProperty("buttonRole", "operator");
    ui->btnInverse->setProperty("buttonRole", "operator");
    ui->btnSquared->setProperty("buttonRole", "operator");
    ui->btnSqrt->setProperty("buttonRole", "operator");
    ui->btnSign->setProperty("buttonRole", "operator");
    ui->btnClear->setProperty("buttonRole", "operator");
    ui->btnDelet->setProperty("buttonRole", "operator");
    // 假设您的 "CE" 按钮 objectName 是 btnClearEntry
    // ui->btnClearEntry->setProperty("buttonRole", "operator");

    // 等于号按钮
    ui->btnEquals->setProperty("buttonRole", "equals");

    // --- 在这里调用一个函数来应用样式 ---
    applyStyles();

    // --- 填充键盘按键到按钮的映射表 ---
    keyToButtonMap[Qt::Key_0] = ui->btnNum0;
    keyToButtonMap[Qt::Key_1] = ui->btnNum1;
    keyToButtonMap[Qt::Key_2] = ui->btnNum2;
    keyToButtonMap[Qt::Key_3] = ui->btnNum3;
    keyToButtonMap[Qt::Key_4] = ui->btnNum4;
    keyToButtonMap[Qt::Key_5] = ui->btnNum5;
    keyToButtonMap[Qt::Key_6] = ui->btnNum6;
    keyToButtonMap[Qt::Key_7] = ui->btnNum7;
    keyToButtonMap[Qt::Key_8] = ui->btnNum8;
    keyToButtonMap[Qt::Key_9] = ui->btnNum9;

    keyToButtonMap[Qt::Key_Plus] = ui->btnPlus;
    keyToButtonMap[Qt::Key_Minus] = ui->btnMinus;
    keyToButtonMap[Qt::Key_Asterisk] = ui->btnMulti; // * 键
    keyToButtonMap[Qt::Key_Slash] = ui->btnDevide; // / 键
    keyToButtonMap[Qt::Key_Period] = ui->btnPeriod; // . 键

    // 等于号，同时映射 Enter 和 Return 键
    keyToButtonMap[Qt::Key_Enter] = ui->btnEquals;
    keyToButtonMap[Qt::Key_Return] = ui->btnEquals;

    keyToButtonMap[Qt::Key_Backspace] = ui->btnDelet; // Backspace 键
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::applyStyles()
{
    // 定义一个包含所有样式的字符串
    QString qss = R"(
        /* === 全局按钮样式 === */
        QPushButton {
            color: white;
            border: none;
            font-size: 16pt;
            border-radius: 5px;/*设置按钮的边角为圆角，半径为5像素，让按钮看起来更柔和。*/
        }
        QPushButton:hover {
            background-color: #777; /* 通用的悬停效果 */
        }
        /* --- 新增: 按下状态的样式 --- */
        QPushButton:pressed {
            background-color: #111; /* 设置一个比普通状态更深的颜色 */
        }

        /* === 数字按钮样式 (根据自定义属性选择) === */
        QPushButton[buttonRole="number"] {
            background-color: #333;
        }
        QPushButton[buttonRole="number"]:hover {
            background-color: #444;
        }
        /* --- 新增: 数字按钮按下状态 --- */
        QPushButton[buttonRole="number"]:pressed {
            background-color: #222;
        }

        /* === 运算符和功能按钮样式 === */
        QPushButton[buttonRole="operator"] {
            background-color: #555;
        }
        QPushButton[buttonRole="operator"]:hover {
            background-color: #666;
        }
        QPushButton[buttonRole="operator"]:pressed {
            background-color: #444;
        }

        /* === 等于号按钮样式 === */
        QPushButton[buttonRole="equals"] {
            background-color: #0078d7; /* 蓝色 */
        }
        QPushButton[buttonRole="equals"]:hover {
            background-color: #005a9e; /* 深蓝色 */
        }
        QPushButton[buttonRole="equals"]:pressed {
            background-color: #004a8e; /* 比悬停更深的蓝色 */
        }

        /* === 显示屏样式 === */
        QLineEdit {
            background-color: #222;
            color: white;
            border: none;
            font-size: 28pt;
            qproperty-alignment: 'AlignRight | AlignVCenter';/*它将文本在水平方向上右对齐，在垂直方向上居中对齐。这是实现计算器显示效果的关键*/
        }

        /* === 主窗口背景色 === */
        QMainWindow, QWidget#centralWidget {/*将主窗口和中心控件的背景色设置为最深的灰色*/
            background-color: #111;
        }
    )";

    // 将样式表应用到整个主窗口
    // 样式会通过继承自动传递给所有子控件
    this->setStyleSheet(qss);
}

void MainWindow::btnNumsClicked()
{

    QString digit = qobject_cast<QPushButton *>(sender())->text();

    if (waitingForNewOperand) { // 如果按下了双操作符
        currentOperand = "0"; // 重置当前操作数
        waitingForNewOperand = false;
    }

    if(currentOperand=="0"&&digit=="0")
        digit = "";
    if(digit!="0"&&currentOperand=="0")
        currentOperand = "";
    currentOperand += digit;
    ui->display->setText(currentOperand);
}

void MainWindow::on_btnPeriod_clicked()
{

    if(!currentOperand.contains("."))
        currentOperand+= qobject_cast<QPushButton *>(sender())->text();
    ui->display->setText(currentOperand);
}


void MainWindow::on_btnDelet_clicked()
{
    if(waitingForNewOperand == true)
        return;

    currentOperand = currentOperand.left(currentOperand.length()-1);
    if(currentOperand.isEmpty()) currentOperand = "0";
    ui->display->setText(currentOperand);
}


void MainWindow::on_btnClear_clicked()
{
    currentOperand = "0";
    pendingOperator.clear();
    waitingForNewOperand = true;

    ui->display->setText(currentOperand);
    ui->statusbar->clearMessage();
}

void MainWindow::btnBinaryOperatorClicked()
{
    // 如果不是在等待新操作数的状态，说明可以进行一次计算
    if (!waitingForNewOperand) {
        calculate(); // 计算之前的结果
    }

    // 保存当前按下的运算符
    pendingOperator = qobject_cast<QPushButton *>(sender())->text();
    waitingForNewOperand = true; // 准备接收下一个操作数
}


void MainWindow::on_btnEquals_clicked()
{
    calculate();
    pendingOperator.clear();
}

static double lastOperand = 0.0;

bool MainWindow::calculate()
{
    double rightOperand = currentOperand.toDouble();
    double result = 0.0;

    if(pendingOperator.isEmpty()){
        lastOperand=rightOperand;
        return true;
    }

    if(pendingOperator == "+"){
        result = lastOperand+rightOperand;
    }
    else if(pendingOperator == "-"){
        result = lastOperand-rightOperand;
    }
    else if(pendingOperator == "×"){
        result = lastOperand*rightOperand;
    }
    else if(pendingOperator == "÷"){
        if (rightOperand == 0.0) {
            // 处理除以零的错误
            ui->statusbar->showMessage("除数不能为零！", 3000);
            return false;
        }
        result = lastOperand/rightOperand;
    }

    // 更新显示和状态
    currentOperand = QString::number(result);
    ui->display->setText(currentOperand);
    lastOperand = result; // 本次结果作为下一次运算的左操作数
    waitingForNewOperand = true; // 计算完成，等待新输入

    return true;
}

void MainWindow::on_btnPercentage_clicked()
{
    double number = currentOperand.toDouble();

    number*=0.01;
    currentOperand=QString::number(number);

    ui->display->setText(currentOperand);
}


void MainWindow::on_btnInverse_clicked()
{
    double number = currentOperand.toDouble();
    if(number==0){
        ui->statusbar->showMessage("分母不能为零！", 3000);
        return;
    }
    number = 1/number;
    currentOperand=QString::number(number);

    ui->display->setText(currentOperand);
}


void MainWindow::on_btnSquared_clicked()
{
    double number = currentOperand.toDouble();
    number*=number;
    currentOperand=QString::number(number);

    ui->display->setText(currentOperand);
}



void MainWindow::on_btnSqrt_clicked()
{
    double number = currentOperand.toDouble();
    if(number<0){
        ui->statusbar->showMessage("不合法的输入！", 3000);
        return;
    }
    number = qSqrt(number);
    currentOperand=QString::number(number);

    ui->display->setText(currentOperand);
}


void MainWindow::on_btnSign_clicked()
{
    double number = currentOperand.toDouble();
    if(number!=0){
        number = -number;
    }
    currentOperand=QString::number(number);

    ui->display->setText(currentOperand);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // 检查按下的键是否在我们的映射表中
    if (keyToButtonMap.contains(event->key())) {
        QPushButton *button = keyToButtonMap[event->key()];

        // 关键: 将按钮的视觉状态设置为“按下”
        button->setDown(true);
    } else {
        // 如果不是我们关心的键，则调用基类的处理方法
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    // 检查释放的键是否在我们的映射表中
    // event->isAutoRepeat() 用于过滤掉按键自动重复产生的释放事件
    if (keyToButtonMap.contains(event->key()) && !event->isAutoRepeat()) {
        // event->isAutoRepeat() 是一个重要的补充。
        // 当用户长按一个键时，系统会先发送一个 press 事件，然后连续发送多个 press 和 release 的配对事件（自动重复）。
        // 我们不希望在这些中间的 release 事件中触发逻辑，只关心用户真正松开手的那一次。
        // isAutoRepeat() 会在自动重复产生的事件中返回 true，所以我们用 ! 来过滤掉它们。
        QPushButton *button = keyToButtonMap[event->key()];

        // 关键: 恢复按钮的视觉状态
        button->setDown(false);

        // 关键: 触发按钮的点击动画和信号
        // 这会执行所有连接到该按钮clicked()信号的槽函数
        button->animateClick();
    } else {
        QMainWindow::keyReleaseEvent(event);
    }
}

void MainWindow::on_btnCE_clicked()
{
    currentOperand = "0";
    ui->display->setText(currentOperand);
    waitingForNewOperand = true;
}

