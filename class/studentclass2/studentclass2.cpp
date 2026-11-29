#include "studentclass2.h"

StudentClass2::StudentClass2()
{
    setStudentId(0);
    setClassId(0);
    setGroupId(0);
    setGroupStudentId(0);
    setStudentName("");
    setSelectedTimes(0);
}

int StudentClass2::getStudentId()
{
    return studentId;
}

void StudentClass2::setStudentId(int id)
{
    studentId = id;
}

int StudentClass2::getClassId()
{
    return classId;
}

void StudentClass2::setClassId(int id)
{
    classId = id;
}

int StudentClass2::getGroupId()
{
    return groupId;
}

void StudentClass2::setGroupId(int id)
{
    groupId = id;
}

int StudentClass2::getGroupStudentId()
{
    return groupStudentId;
}

void StudentClass2::setGroupStudentId(int id)
{
    groupStudentId = id;
}

QString StudentClass2::getStudentName()
{
    return studentName;
}

void StudentClass2::setStudentName(QString name)
{
    studentName = name;
}

int StudentClass2::getSelectedTimes()
{
    return selectedTimes;
}

void StudentClass2::setSelectedTimes(int times)
{
    selectedTimes = times;
}

QDateTime StudentClass2::getSelectedDatetime()
{
    return selectedDatetime;
}

void StudentClass2::setSelectedDatetime(QDateTime dateTime)
{
    selectedDatetime = dateTime;
}
