#ifndef NUMBERPAGE_H
#define NUMBERPAGE_H

#include <QTimer>
#include "basicpage/basicpage.h"
#include "studentservice/studentservice.h"
#include "catchnumberservice/catchnumberservice.h"
#include "groupservice/groupservice.h"
#include "catchpage/catchnamewidget.h"

namespace Ui {
class NumberPage;
}

class NumberPage : public BasicPage
{
    Q_OBJECT
public:
    explicit NumberPage(QWidget *parent = nullptr);
    ~NumberPage();
private:
    Ui::NumberPage *ui;
    QTimer timer;
    int showNum;
    StudentService * serviceStudent = nullptr;
    CatchNumberService * serviceCatchNumber = nullptr;
    GroupService * serviceGroup = nullptr;
    int selectedStudentId = -1;
    int selectedStudentPos = -1;
    QList<CatchNameWidget *> nameList;
private:
    void initService() override;
    void connectSignal() override;
    void loadStudent();
    void setStudent();
private slots:
    void signalNowClassChangeSlot(int classId);
    void signalCatchStudentSlot(int pos,int studentId);
    void signalCatchStudentAddSlot(int studentId);
    void signalLoadGoupSlot();
    void showNameSlot();
    void on_pushButton_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
};

#endif // NUMBERPAGE_H
