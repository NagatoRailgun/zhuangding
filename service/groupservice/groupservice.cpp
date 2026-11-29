#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include "groupservice.h"
#include "studentservice/studentservice.h"
#include "fileservice/fileservice.h"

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
    loadFileData(groupNum,studentNum);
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
    studentId =0;
    groupId =0;
    for(int i = 0;i<num1;i++){
        for(int j = 0;j<num2;j++){
            StudentClass2 student;
            student.setClassId(classId);
            student.setStudentId(studentId);
            student.setGroupId(groupId);
            student.setGroupStudentId(j);
            QString name = tr("Grp")+" "+QString::number(i+1)+" "+tr("Stu")+" "+QString::number(j+1);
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

QList<int> GroupService::getStudentIds(std::function<bool(StudentClass2)>check)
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

QString GroupService::getAllDataToJson()
{
    QString data;
    int classId = StudentService::getInstance()->getNowClassId();
    data = updateFileData(classId,groupNum,studentNum);
    return data;
}

QString GroupService::updateFileData(int classId,int groupNum,int studentNum)
{
    QJsonArray ndataArray;
    QJsonDocument dt = QJsonDocument::fromJson(FileService::getInstance()->loadGroup());
    QJsonObject ndataItem;
    bool existFlag;
    if(classId<0){
        return "";
    }
    ndataItem.insert("classId",classId);
    ndataItem.insert("groupNum",groupNum);
    ndataItem.insert("studentNum",studentNum);
    if(!dt.isArray()){
        qDebug()<<"["<<serviceName<<"]"<<tr("fail to load json data");
        if(groupNum>=0 && studentNum>=0 ){
            ndataArray.append(ndataItem);
        }
        if(!ndataArray.count()){
            return "";
        }
        dt.setArray(ndataArray);
        return QString::fromUtf8(dt.toJson(QJsonDocument::Compact));
    }
    QJsonArray dataArray = dt.array();
    existFlag = false;
    for(int i = 0;i<dataArray.count();i++){
        if(!dataArray[i].isObject()){
            continue;
        }
        QJsonObject dataItem = dataArray[i].toObject();
        if(dataItem["classId"] != StudentService::getInstance()->getNowClassId()){
            ndataArray.append(dataItem);
            continue;
        }
        existFlag = true;
        if(groupNum>=0 && studentNum>=0 ){
            ndataArray.append(ndataItem);
        }
    }
    if(!existFlag){
        if(groupNum>=0 && studentNum>=0 ){
            ndataArray.append(ndataItem);
        }
    }
    if(!ndataArray.count()){
        return "";
    }
    dt.setArray(ndataArray);
    return QString::fromUtf8(dt.toJson(QJsonDocument::Compact));
}

void GroupService::loadFileData(int & groupNum,int & studentNum)
{
    QJsonArray dataArray;
    int classId = StudentService::getInstance()->getNowClassId();
    groupNum = -1;
    studentNum = -1;
    if(classId<0){
        qDebug()<<"["<<serviceName<<"]"<<tr("no selected class");
        return;
    }
    QJsonDocument dt = QJsonDocument::fromJson(FileService::getInstance()->loadGroup());
    if(!dt.isArray()){
        qDebug()<<"["<<serviceName<<"]"<<tr("fail to load json data");
        return;
    }
    dataArray = dt.array();
    for(int i = 0;i<dataArray.count();i++){
        if(!dataArray[i].isObject()){
            continue;
        }
        QJsonObject dataItem = dataArray[i].toObject();
        if(dataItem["classId"].toInt() != classId){
            continue;
        }
        groupNum = dataItem["groupNum"].toInt();
        studentNum = dataItem["studentNum"].toInt();
        emit signalLoadGoup(groupNum,studentNum);
        return;
    }
}

void GroupService::afterChangeClass()
{
    loadFileData(groupNum,studentNum);
}
