#ifndef CATCHNUMBERSERVICE_H
#define CATCHNUMBERSERVICE_H

#include "basicservice/basicservice.h"

class CatchNumberService : public BasicService
{
    Q_OBJECT
public:
    typedef struct {
        int studentId;
        QString name;
        int chance;
    }SelectStudentData;
private:
    typedef struct {
        int keyNum;//权重组（等级或选中次数）
        int weight;//总权重
        int minCount;//最小选中次数
    }CatchWeight;
public:
    ~CatchNumberService();
    static CatchNumberService *  getInstance(QObject * parent  = nullptr);
    void initBasicData() override;
    void afterInitService() override;
    void beforeCloseService() override;
    int getLastCatchStudentId();
    void addSelectStudentToList(int pos);
    void catch1Time();//单次可重复抽取
    void catch1TimeRepeatless();//单次不可重复抽取
    void catch1TimeOfEachGroup();//每组单次轮抽
    void everyGroupCatch1Time();//每组抽一个
    QList<SelectStudentData> getSelectedStudentList();
    void afterChangeClass();//载入文件保存数据
private:
    static CatchNumberService * instance;
    QList<SelectStudentData>selectedStudentIdList;
    QList<SelectStudentData>nowSelectedStudentIdList;
    QList<int>studentIdPool;//多次抽取池
    QList<int>studentIdPool2;//单次不可重复抽取专用池
    int nowGropId = -1;
private:
    explicit CatchNumberService(QObject *parent = nullptr);
    QList<int> makeStudentIdPool(bool needCatchTimesCheckFlag,int groupId = -1);//做成学生id抽取池
    SelectStudentData makeCatchStudentData(int studentId,QList<int>idPool);
    int countChance(int studentId,QList<int>idPool);
    QList<int> removeIdfromPool(int studentId,QList<int>idPool);
    void makeWeightListMinCount(QList<CatchWeight>&list,int keyNum,int selectTimes);
    void makeWeightListWeight(QList<CatchWeight>&list,int keyNum,int selectTimes);
    void makeWeightPool(QList<int>&idPool,QList<CatchWeight>&list,int studentId,int keyNum);
    void cleanWaitingData();
signals:
    void signalCatchStudent(int pos,int studentId);
    void signalCatchStudentAdd(int studentId);
};
#endif // CATCHNUMBERSERVICE_H
