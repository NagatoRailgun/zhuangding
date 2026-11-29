#include "groupservice.h"
#include "studentservice/studentservice.h"

GroupService::GroupService(QObject *parent)
    : BasicService{parent}
{
    serviceName = tr("Group Service");
    if(!instance){
        instance = this;
        qDebug()<<"["<<serviceName<<"]"<<tr("service started");
    }
}

GroupService::~GroupService(){
    instance = nullptr;
    qDebug()<<"["<<serviceName<<"]"<<tr("service closed");
}

GroupService * GroupService::getInstance(QObject * parent){
    if(instance){
        return instance;
    }
    return new GroupService(parent);
}

GroupService * GroupService::instance = nullptr;

void GroupService::initBasicData()
{

}

void GroupService::afterInitService()
{

}

void GroupService::beforeCloseService(){
    qDebug()<<"["<<serviceName<<"]"<<tr("service closing");
}

void GroupService::setStudent(int num1,int num2)
{
    studentList.clear();
    int studentId,groupId;
    int classId = StudentService::getInstance()->getNowClassId();
    groupNum = num1;
    studentNum = num2;
    qDebug()<<"["<<serviceName<<"]"<<tr("set group num:")<<num1<<","<<tr("set student num:")<<num2;
    studentId =1;
    groupId =1;
    for(int i = 0;i<num1;i++){
        for(int j = 0;j<num2;j++){
            StudentClass2 student;
            student.setClassId(classId);
            student.setStudentId(studentId);
            student.setGroupId(groupId);
            student.setGroupStudentId(j);
            QString name = tr("Group")+" "+QString::number(i+1)+" "+tr("Student")+" "+QString::number(j+1);
            student.setStudentName(name);
            studentList.push_back(student);
            studentId++;
        }
        groupId++;
    }
}

int GroupService::getAllStudentNum()
{
    return studentList.count();
}

int GroupService::getGroupNum()
{
    return groupNum;
}

int GroupService::getStudentNum()
{
    return studentNum;
}

QList<int> GroupService::getStudentIds(bool(*check)(StudentClass2))
{
    QList<int>list;
    for(int i = 0;i<studentList.count();i++){
        if(check){
            if(!check(studentList[i])){
                continue;
            }
        }
        list.push_back(studentList[i].getStudentId());
    }
    return list;
}

StudentClass2 GroupService::getStudent(int studentId)
{
    StudentClass2 student;
    for(int i = 0;i<studentList.count();i++){
        if(studentList[i].getStudentId() == studentId){
            return studentList[i];
        }
    }
    return student;
}

void GroupService::countSelect(int studentId)
{
    for (int i = 0; i < studentList.count(); ++i) {
        if(studentList[i].getStudentId() == studentId){
            studentList[i].setSelectedTimes(studentList[i].getSelectedTimes()+1);
            studentList[i].setSelectedDatetime(QDateTime::currentDateTime());
            break;
        }
    }
}
