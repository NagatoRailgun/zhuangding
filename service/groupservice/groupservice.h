#ifndef GROUPSERVICE_H
#define GROUPSERVICE_H

#include <QList>
#include "basicservice/basicservice.h"
#include "studentclass2/studentclass2.h"

class GroupService : public BasicService
{
    Q_OBJECT
public:
    ~GroupService();
    static GroupService *  getInstance(QObject * parent  = nullptr);
    void initBasicData() override;
    void afterInitService() override;
    void beforeCloseService() override;
    void setStudent(int groupNum,int studentNum);
    int getAllStudentNum();
    int getGroupNum();
    int getStudentNum();
    QList<int> getStudentIds(std::function<bool(StudentClass2)>check = nullptr);
    StudentClass2 getStudent(int studentId);
    void countSelect(int studentId);
    QString getAllDataToJson();
    void afterChangeClass();
private:
    static GroupService * instance;
    QList<StudentClass2> studentList;
    int groupNum = -1;
    int studentNum = -1;
private:
    explicit GroupService(QObject *parent = nullptr);
    QString updateFileData(int classId,int groupNum,int studentNum);
    void loadFileData(int & groupNum,int & studentNum);
signals:
    void signalLoadGoup(int groupNum,int studentNum);
};
#endif // GROUPSERVICE_H
