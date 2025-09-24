#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include<QMainWindow>
#include<QProgressBar>
#include<QLabel>
#include<QSpinBox>
#include<QFontComboBox>
#include<QToolButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    QLabel *fLabCurFile;
    QProgressBar *progressBar;
    QSpinBox *spinFontSize;
    QFontComboBox *comboFont;

    void iniUI();
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actCut_triggered();

    void on_actNew_triggered();

    void on_actCopy_triggered();

    void on_actOpen_triggered();

    void on_actS_triggered();

    void on_actXT_triggered();

    void on_actCT_triggered();

    void on_actXHX_triggered();

    // 添加以下两个新的槽函数声明
    void on_spinFontSize_valueChanged(int fontSize);  // 字体大小变更槽函数
    void on_comboFont_currentFontChanged(const QFont &font);  // 字体选择变更槽函数
    void on_actAbout_triggered();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
