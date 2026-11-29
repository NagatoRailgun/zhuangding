#ifndef FILESERVICE_H
#define FILESERVICE_H

#include "basicservice/basicservice.h"

class FileService : public BasicService
{
    Q_OBJECT
public:
    ~FileService();
    static FileService *  getInstance(QObject * parent  = nullptr);
    void initBasicData() override;
    void afterInitService() override;
    void beforeCloseService() override;
    void saveData();
    void saveOption();
    void saveCatch();
    void saveGroup();
    void deleteCatch(int classId);
    bool checkDataFile();
    bool checkOptionFile();
    QByteArray loadData();
    QByteArray loadOption();
    QByteArray loadCatch();
    QByteArray loadGroup();
    void saveAllData();
private:
    static FileService * instance;
private:
    explicit FileService(QObject *parent = nullptr);
    void saveDataToFile(QString dataJsonString,QString fileName,bool isEmpty);
    QByteArray loadDataFromFile(QString fileName);
    bool checkFileExsit(QString fileName);
signals:
};
#endif // FILESERVICE_H
