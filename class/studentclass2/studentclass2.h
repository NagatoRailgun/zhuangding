#ifndef STUDENTCLASS2_H
#define STUDENTCLASS2_H

#include <QString>
#include <QDateTime>

class StudentClass2
{
public:
    StudentClass2();
    int getStudentId();
    void setStudentId(int id);
    int getClassId();
    void setClassId(int id);
    int getGroupId();
    void setGroupId(int id);
    int getGroupStudentId();
    void setGroupStudentId(int id);
    QString getStudentName();
    void setStudentName(QString name);
    int getSelectedTimes();
    void setSelectedTimes(int times);
    QDateTime getSelectedDatetime();
    void setSelectedDatetime(QDateTime dateTime);
private:
    int studentId;//系统id
    int classId;//班级系统id
    int groupId;//小组id
    int groupStudentId;//组内id
    QString studentName;//姓名
    int selectedTimes;//累计选中次数
    QDateTime selectedDatetime;//上次被选时间
};

#endif // STUDENTCLASS2_H
