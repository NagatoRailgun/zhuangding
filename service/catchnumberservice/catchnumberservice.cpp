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

    nowSelectedStudentIdList.clear();
    nStudentNum = GroupService::getInstance()->getAllStudentNum();
    if(!nStudentNum){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    studentIdPool = makeStudentIdPool(false);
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

void CatchNumberService::catch1TimeRepeatless()
{
    int rnum;

    nowSelectedStudentIdList.clear();
    if(!GroupService::getInstance()->getAllStudentNum()){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    if(!studentIdPool2.count()){
        //抽光就重新补充
        studentIdPool2 = makeStudentIdPool(false);
    }
    if(!studentIdPool2.count()){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    qDebug()<<"["<<serviceName<<"]"<<tr("1 time repeatless catch started");
    rnum = QRandomGenerator::global()->bounded(0,studentIdPool2.count());
    qDebug()<<"["<<serviceName<<"]"<<tr("make random number:")<<rnum;
    SelectStudentData catchData = makeCatchStudentData(studentIdPool2[rnum],studentIdPool2);
    nowSelectedStudentIdList.push_back(catchData);
    OptionClass opt = OptionService::getInstance()->getOption();
    if(opt.getInheritRepeat()==OptionClass::INHERITREPEAT_TYPETYPE_ABLE){
        GroupService::getInstance()->countSelect(studentIdPool2[rnum]);//抽中统计更新
    }
    //抽到一个就把id池里的id丢掉
    studentIdPool2 = removeIdfromPool(studentIdPool2[rnum],studentIdPool2);
    emit signalCatchStudent(0,nowSelectedStudentIdList[0].studentId);
}

void CatchNumberService::catch1TimeOfEachGroup()
{
    int rnum;

    nowSelectedStudentIdList.clear();
    if(!GroupService::getInstance()->getAllStudentNum()){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    if(nowGropId == -1){
        nowGropId = 0;
    }
    studentIdPool = makeStudentIdPool(false,nowGropId);
    if(!studentIdPool.count()){
        if(nowGropId<=GroupService::getInstance()->getGroupNum()-1){
            nowGropId++;
        }else{
            nowGropId = 0;
        }
    }
    qDebug()<<"["<<serviceName<<"]"<<tr("1 time each group catch started");
    rnum = QRandomGenerator::global()->bounded(0,studentIdPool.count());
    qDebug()<<"["<<serviceName<<"]"<<tr("make random number:")<<rnum;
    SelectStudentData catchData = makeCatchStudentData(studentIdPool[rnum],studentIdPool);
    nowSelectedStudentIdList.push_back(catchData);
    OptionClass opt = OptionService::getInstance()->getOption();
    if(opt.getInheritRepeat()==OptionClass::INHERITREPEAT_TYPETYPE_ABLE){
        GroupService::getInstance()->countSelect(studentIdPool[rnum]);//抽中统计更新
    }

    if(nowGropId<GroupService::getInstance()->getGroupNum()-1){
        nowGropId++;
    }else{
        nowGropId = 0;
    }
    emit signalCatchStudent(0,nowSelectedStudentIdList[0].studentId);
}

void CatchNumberService::everyGroupCatch1Time()
{
    int rnum;

    nowSelectedStudentIdList.clear();
    if(!GroupService::getInstance()->getAllStudentNum()){
        qDebug()<<"["<<serviceName<<"]"<<tr("no student");
        return;
    }
    qDebug()<<"["<<serviceName<<"]"<<tr("every group catch 1 time started");
    for(int groupId = 0; groupId<GroupService::getInstance()->getGroupNum(); groupId++){
        studentIdPool = makeStudentIdPool(false,groupId);
        if(!studentIdPool.count()){
            qDebug()<<"["<<serviceName<<"]"<<tr("no student");
            return;
        }
        rnum = QRandomGenerator::global()->bounded(0,studentIdPool.count());
        qDebug()<<"["<<serviceName<<"]"<<tr("make group ")<<(groupId+1)<<tr("  random number:")<<rnum;
        SelectStudentData catchData = makeCatchStudentData(studentIdPool[rnum],studentIdPool);
        nowSelectedStudentIdList.push_back(catchData);
        OptionClass opt = OptionService::getInstance()->getOption();
        if(opt.getInheritRepeat()==OptionClass::INHERITREPEAT_TYPETYPE_ABLE){
            GroupService::getInstance()->countSelect(studentIdPool[rnum]);//抽中统计更新
        }
        //抽到一个就把id池里的id丢掉
        studentIdPool = removeIdfromPool(studentIdPool[rnum],studentIdPool);
    }
    emit signalCatchStudent(0,nowSelectedStudentIdList[0].studentId);
}

QList<int> CatchNumberService::removeIdfromPool(int studentId,QList<int>idPool)
{
    for(int i = 0;i<idPool.count();i++){
        if(idPool[i] == studentId){
            idPool.removeAt(i);
            i--;
        }
    }
    return idPool;
}

QList<int> CatchNumberService::makeStudentIdPool(bool needCatchTimesCheckFlag,int groupId)
{
    OptionClass opt = OptionService::getInstance()->getOption();
    QList<int> pool;
    if(groupId<0){
        pool = GroupService::getInstance()->getStudentIds();
    }else{
        pool = GroupService::getInstance()->getStudentIds([=](StudentClass2 student)->bool{
            if(student.getGroupId() == groupId){
                return true;
            }
            return false;
        });
    }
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

void CatchNumberService::afterChangeClass()
{
    cleanWaitingData();
}

void CatchNumberService::cleanWaitingData()
{
    qDebug()<<"["<<serviceName<<"]"<<tr("clean waiting data");
    selectedStudentIdList.clear();
    nowSelectedStudentIdList.clear();

    studentIdPool.clear();
    studentIdPool2.clear();
}
