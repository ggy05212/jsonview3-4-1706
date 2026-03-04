#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "messagestruct.h"
#include <QObject>
#include <QJsonObject>
#include<QJsonArray>
class DataManager : public QObject
{
    Q_OBJECT
public:
    static DataManager* instance();

    void clearAll();
    MessageRoot& getRoot();

    // 导出 JSON
    QJsonObject toJson() const;
    void saveJsonFile(const QString& filePath = "");

private:
    explicit DataManager(QObject *parent = nullptr);
    static DataManager* inst;

    // 【真正存储】你要的完整结构
    MessageRoot m_root;
};

#endif // DATAMANAGER_H
