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
    QList<int> getStudentIds(bool(*check)(StudentClass2) = nullptr);
    StudentClass2 getStudent(int studentId);
    void countSelect(int studentId);
private:
    static GroupService * instance;
    QList<StudentClass2> studentList;
    int groupNum;
    int studentNum;
private:
    explicit GroupService(QObject *parent = nullptr);
signals:
};
#endif // GROUPSERVICE_H
