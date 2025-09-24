#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QMessageBox>
#include<QFont>
void MainWindow::iniUI()
{
    fLabCurFile=new QLabel;
    fLabCurFile->setMidLineWidth(50);
    fLabCurFile->setText("当前文件：");
    ui->statusBar->addWidget(fLabCurFile);

    progressBar=new QProgressBar;
    progressBar->setMinimum(5);
    progressBar->setMaximum(50);
    progressBar->setValue(ui->textEdit->font().pointSize());
    ui->statusBar->addWidget(progressBar);

    spinFontSize=new QSpinBox;
    spinFontSize->setMinimum(5);
    spinFontSize->setMaximum(50);
    ui->toolBar->addWidget(new QLabel("字体大小"));
    ui->toolBar->addWidget(spinFontSize);
    connect(spinFontSize, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::on_spinFontSize_valueChanged);

    comboFont=new QFontComboBox;
    ui->toolBar->addWidget(new QLabel("字体"));
    ui->toolBar->addWidget(comboFont);
    connect(comboFont, &QFontComboBox::currentFontChanged,
            this, &MainWindow::on_comboFont_currentFontChanged);

    // 新增：创建About工具按钮
    QToolButton *btnAbout = new QToolButton(this);
    btnAbout->setText("关于");  // 设置按钮文本
    btnAbout->setToolTip("显示关于信息");  // 设置鼠标悬停提示
    ui->toolBar->addWidget(btnAbout);  // 添加到工具栏

    // 连接About按钮的点击信号到槽函数
    connect(btnAbout, &QToolButton::clicked, this, &MainWindow::on_actAbout_triggered);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    iniUI();
    setCentralWidget(ui->textEdit);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actCut_triggered()
{
    ui->textEdit->cut();

}


void MainWindow::on_actNew_triggered()
{
    if (QMessageBox::question(this, "提示", "是否保存当前内容？") == QMessageBox::Yes) {
        // 这里可以添加保存逻辑（如调用保存函数）
    }

    // 清空文本编辑区域，实现“新建”效果
    ui->textEdit->clear();
}


void MainWindow::on_actCopy_triggered()
{
    ui->textEdit->copy();
}


void MainWindow::on_actOpen_triggered()
{

}


void MainWindow::on_actS_triggered()
{
     ui->textEdit->paste();
}



void MainWindow::on_actXT_triggered()
{
    QTextCharFormat format;
    format.setFontItalic(!ui->textEdit->currentCharFormat().fontItalic()); // 切换斜体状态
    ui->textEdit->mergeCurrentCharFormat(format);
}


void MainWindow::on_actCT_triggered()
{
    QTextCharFormat format;
    format.setFontWeight(ui->textEdit->currentCharFormat().fontWeight() == QFont::Bold ? QFont::Normal : QFont::Bold); // 切换粗体状态
    ui->textEdit->mergeCurrentCharFormat(format);
}


void MainWindow::on_actXHX_triggered()
{
    QTextCharFormat format;
    format.setFontUnderline(!ui->textEdit->currentCharFormat().fontUnderline()); // 切换下划线状态
    ui->textEdit->mergeCurrentCharFormat(format);
}
void MainWindow::on_spinFontSize_valueChanged(int fontSize)
{
    QTextCharFormat format;
    format.setFontPointSize(fontSize);
    ui->textEdit->mergeCurrentCharFormat(format);
    progressBar->setValue(fontSize);
}

void MainWindow::on_comboFont_currentFontChanged(const QFont &font)
{
    QTextCharFormat format;
    format.setFont(font);
    ui->textEdit->mergeCurrentCharFormat(format);
}
// 新增：实现About窗口功能
void MainWindow::on_actAbout_triggered()
{
    // 创建一个消息框作为About窗口
    QMessageBox aboutBox(this);
    aboutBox.setWindowTitle("关于");  // 设置窗口标题
    aboutBox.setIcon(QMessageBox::Information);  // 设置图标

    // 设置显示的信息，包括姓名、学号等
    QString info = "文本编辑器 v1.0\n\n";
    info += "开发者：黄晓航\n";  // 替换为实际姓名
    info += "学号：2023414290414\n";  // 替换为实际学号
    info += "日期：2025/9/24";

    aboutBox.setText(info);
    aboutBox.setStandardButtons(QMessageBox::Ok);  // 只显示OK按钮
    aboutBox.exec();  // 显示窗口
}

