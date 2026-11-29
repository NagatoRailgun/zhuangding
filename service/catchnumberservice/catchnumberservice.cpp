#include<QRandomGenerator>
#include "catchnumberservice.h"
#include "groupservice/groupservice.h"
#include "optionservice/optionservice.h"

CatchNumberService::CatchNumberService(QObject *parent)
    : BasicService{parent}
{
    serviceName = tr("Catch Number Service");
    if(!instance){
        instance = this;
        qDebug()<<"["<<serviceName<<"]"<<tr("service started");
    }
}

CatchNumberService::~CatchNumberService(){
    instance = nullptr;
    qDebug()<<"["<<serviceName<<"]"<<tr("service closed");
}

CatchNumberService * CatchNumberService::getInstance(QObject * parent){
    if(instance){
        return instance;
    }
    return new CatchNumberService(parent);
}

CatchNumberService * CatchNumberService::instance = nullptr;

void CatchNumberService::initBasicData()
{

}

void CatchNumberService::afterInitService()
{

}

void CatchNumberService::beforeCloseService(){
    qDebug()<<"["<<serviceName<<"]"<<tr("service closing");
}

int CatchNumberService::getLastCatchStudentId()
{
    if(selectedStudentIdList.count()>0){
        return selectedStudentIdList[selectedStudentIdList.count()-1].studentId;
    }
    return -1;
}

void CatchNumberService::catch1Time()
{
    int rnum;
    int nStudentNum;
    int groupNum = GroupService::getInstance()->getGroupNum();
    int studentNum = GroupService::getInstance()->getStudentNum();

    nowSelectedStudentIdList.clear();
    nStudentNum = GroupService::getInstance()->getAllStudentNum();
    studentIdPool = makeStudentIdPool(false);
    if(!nStudentNum){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    qDebug()<<"["<<serviceName<<"]"<<tr("1 time catch started");
    rnum = QRandomGenerator::global()->bounded(0,studentIdPool.count());
    qDebug()<<"["<<serviceName<<"]"<<tr("now student total:")<<nStudentNum;
    qDebug()<<"["<<serviceName<<"]"<<tr("make random number:")<<rnum;
    SelectStudentData catchData = makeCatchStudentData(studentIdPool[rnum],studentIdPool);
    nowSelectedStudentIdList.push_back(catchData);
    OptionClass opt = OptionService::getInstance()->getOption();
    if(opt.getInheritRepeat()==OptionClass::INHERITREPEAT_TYPETYPE_ABLE){
        GroupService::getInstance()->countSelect(studentIdPool[rnum]);//抽中统计更新
    }
    emit signalCatchStudent(0,nowSelectedStudentIdList[0].studentId);
}

QList<int> CatchNumberService::makeStudentIdPool(bool needCatchTimesCheckFlag)
{
    OptionClass opt = OptionService::getInstance()->getOption();
    QList<int> pool = GroupService::getInstance()->getStudentIds();
    QList<int> pool2;
    QList<CatchWeight> selectWeightList;
    for(int i = 0;i<pool.count();i++){
        StudentClass2 data = GroupService::getInstance()->getStudent(pool[i]);
        makeWeightListMinCount(selectWeightList,data.getSelectedTimes(),data.getSelectedTimes());
    }
    //没有优先级设置的话直接退出
    if(!needCatchTimesCheckFlag ||
       (opt.getLevelPriority()!=OptionClass::PRIORITY_TYPE_ABLE &&
       opt.getCountPriority()!=OptionClass::PRIORITY_TYPE_ABLE)){
        return pool;
    }
    //计算权重
    for(int i = 0;i<pool.count();i++){
        StudentClass2 data = GroupService::getInstance()->getStudent(pool[i]);
        makeWeightListWeight(selectWeightList,data.getSelectedTimes(),data.getSelectedTimes());
    }
    //抽取次数越多被抽次数越少、优先级越高的学生抽中概率越大
    for(int i = 0;i<pool.count();i++){
        StudentClass2 data = GroupService::getInstance()->getStudent(pool[i]);
        if(opt.getCountPriority()==OptionClass::PRIORITY_TYPE_ABLE){
            makeWeightPool(pool2,selectWeightList,data.getStudentId(),data.getSelectedTimes());
        }
    }
    pool = pool+pool2;
    return pool;
}

void CatchNumberService::makeWeightListMinCount(QList<CatchWeight>&list,int keyNumber,int selectTimes)
{
    int minweight = -1;
    bool existFlag = 0;
    for(int i = 0;i<list.count();i++){
        if(list[i].keyNum == keyNumber){
            existFlag = true;
            if(selectTimes<list[i].minCount){
                list[i].minCount = selectTimes;
            }
            break;
        }
    }
    if(!existFlag){
        CatchWeight weight;
        weight.weight = 0;
        weight.keyNum = keyNumber;
        weight.minCount = selectTimes;
        list.push_back(weight);
    }
}

void CatchNumberService::makeWeightListWeight(QList<CatchWeight>&list,int keyNum,int selectTimes)
{
    for(int i = 0;i<list.count();i++){
        if(list[i].keyNum<keyNum){
            list[i].weight += selectTimes-list[i].minCount;
        }
    }
}

void CatchNumberService::makeWeightPool(QList<int>&idPool,QList<CatchWeight>&list,int studentId,int keyNum)
{
    for(int i = 0;i<list.count();i++){
        if(list[i].keyNum != keyNum){
            continue;
        }
        for(int j = list[i].weight;j>0;j--){
            idPool.push_back(studentId);
        }
        break;
    }
}

CatchNumberService::SelectStudentData CatchNumberService::makeCatchStudentData(int studentId,QList<int>idPool)
{
    SelectStudentData data;
    StudentClass2 student = GroupService::getInstance()->getStudent(studentId);
    data.studentId = studentId;
    data.name = student.getStudentName();
    data.chance = countChance(studentId,idPool);
    return data;
}

int CatchNumberService::countChance(int studentId,QList<int>idPool)
{
    int count = 0;
    for(int i = 0;i<idPool.count();i++){
        if(idPool[i] == studentId ){
            count++;
        }
    }
    if(idPool.count()){
        count = count*10000/idPool.count();
    }else{
        count = 0;
    }
    return count;
}

void CatchNumberService::addSelectStudentToList(int pos)
{
    int nStudentNum;
    if(pos<0 || pos>=nowSelectedStudentIdList.count()){
        qDebug()<<"["<<serviceName<<"]"<<tr("pos overflow:")<<pos;
        return;
    }
    //普通抓取时
    qDebug()<<"["<<serviceName<<"]"<<tr("catch students add:")<<nowSelectedStudentIdList[pos].studentId;
    selectedStudentIdList.push_back(nowSelectedStudentIdList[pos]);
    emit signalCatchStudentAdd(nowSelectedStudentIdList[pos].studentId);
    if(pos < nowSelectedStudentIdList.count()-1){
        emit signalCatchStudent(pos+1,nowSelectedStudentIdList[pos+1].studentId);
    }
}

QList<CatchNumberService::SelectStudentData> CatchNumberService::getSelectedStudentList()
{
    return selectedStudentIdList;
}
