#include<QRandomGenerator>
#include "numberpage.h"
#include "ui_numberpage.h"

NumberPage::NumberPage(QWidget *parent):
    BasicPage(parent),
    ui(new Ui::NumberPage)
{
    ui->setupUi(this);
    initService();
    connectSignal();
    signalNowClassChangeSlot(serviceStudent->getNowClassId());
    signalLoadGoupSlot();
}

NumberPage::~NumberPage()
{
    delete ui;
}

void NumberPage::initService()
{
    serviceStudent = StudentService::getInstance();
    serviceCatchNumber = CatchNumberService::getInstance();
    serviceGroup = GroupService::getInstance();
}

void NumberPage::connectSignal()
{
    connect(serviceStudent,SIGNAL(signalNowClassChange(int)),this,SLOT(signalNowClassChangeSlot(int)));
    connect(serviceGroup,SIGNAL(signalLoadGoup(int,int)),this,SLOT(signalLoadGoupSlot()));
    connect(serviceCatchNumber,SIGNAL(signalCatchStudent(int,int)),this,SLOT(signalCatchStudentSlot(int,int)));
    connect(serviceCatchNumber,SIGNAL(signalCatchStudentAdd(int)),this,SLOT(signalCatchStudentAddSlot(int)));
    connect(&timer,SIGNAL(timeout()),this,SLOT(showNameSlot()));
}

void NumberPage::signalNowClassChangeSlot(int classId)
{
    if(classId<0){
        return;
    }
    loadStudent();
}

void NumberPage::loadStudent()
{
    int studentId = serviceCatchNumber->getLastCatchStudentId();
    if(studentId<0){
        ui->label_2->setText(tr("Nobody"));
    }else{
        selectedStudentId = studentId;
        StudentClass2 student = serviceGroup->getStudent(selectedStudentId);
        ui->label_2->setText(student.getStudentName());
    }
}

void NumberPage::on_pushButton_clicked()
{
    setStudent();
    serviceCatchNumber->catch1Time();
}


void NumberPage::on_pushButton_4_clicked()
{
    setStudent();
    serviceCatchNumber->catch1TimeRepeatless();
}


void NumberPage::on_pushButton_2_clicked()
{
    setStudent();
    serviceCatchNumber->catch1TimeOfEachGroup();
}


void NumberPage::on_pushButton_3_clicked()
{
    setStudent();
    serviceCatchNumber->everyGroupCatch1Time();
}

void NumberPage::setStudent()
{
    serviceGroup->setStudent(ui->lineEdit->text().toInt(),ui->lineEdit_2->text().toInt());
}

void NumberPage::signalCatchStudentSlot(int pos,int studentId)
{
    showNum = 0;
    selectedStudentPos = pos;
    selectedStudentId = studentId;
    if(pos){
        timer.start(1000);
    }else{
        timer.start(20);
    }
}

void NumberPage::showNameSlot()
{
    int rnum;
    int nStudentNum;
    nStudentNum = StudentService::getInstance()->getNowStudentNum();
    QList<int>studentIdPool = StudentService::getInstance()->getNowStudentId();
    if(selectedStudentPos){
        timer.setInterval(20);
    }
    showNum++;
    if(showNum>20){
        timer.stop();
        StudentClass2 student = serviceGroup->getStudent(selectedStudentId);
        ui->label_2->setText(student.getStudentName());
        serviceCatchNumber->addSelectStudentToList(selectedStudentPos);
        return;
    }
    rnum = QRandomGenerator::global()->bounded(0,nStudentNum);
    StudentClass2 student = serviceGroup->getStudent(studentIdPool[rnum]);
    ui->label_2->setText(student.getStudentName());
}

void NumberPage::signalCatchStudentAddSlot(int)
{
    QString text;
    QList<CatchNumberService::SelectStudentData> data = serviceCatchNumber->getSelectedStudentList();
    for(int i = 0;i<nameList.count();i++){
        delete nameList[i];
        nameList.removeAt(i);
        i--;
    }
    for(int i = data.count()-1; i>=0; i--){
        CatchNameWidget * nameWidget = new CatchNameWidget(ui->widget_13);
        ui->widget_13->layout()->addWidget(nameWidget);
        nameWidget->setName(data[i].name);
        nameWidget->setChance(data[i].chance);
        nameList.push_back(nameWidget);
    }
    for(int i = 0;i<nameList.count();i++){
        if(i == 0){
            nameList[i]->setColor(true);
        }else{
            nameList[i]->setColor(false);
        }
    }
}

void NumberPage::signalLoadGoupSlot()
{
    int groupNum = serviceGroup->getGroupNum();
    int studentNum = serviceGroup->getStudentNum();
    if(groupNum>0){
        ui->lineEdit->setText(QString::number(groupNum));
    }
    if(studentNum>0){
        ui->lineEdit_2->setText(QString::number(studentNum));
    }
}
