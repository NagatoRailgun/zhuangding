#include <QApplication>
#include <QTranslator>
#include "component/mainwindow/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/image/img/icon.ico"));
    QTranslator translator;
    // 加载英文
    if (translator.load(":/language/language/zhuangding_zh_CN.qm"))
    {
        a.installTranslator(&translator);
    }
    MainWindow w;
    w.show();
    return a.exec();
}
