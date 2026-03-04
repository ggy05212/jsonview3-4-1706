#include "DataManager.h"
#include <QFile>
#include <QJsonDocument>
#include <QFileDialog>

DataManager* DataManager::inst = nullptr;

DataManager::DataManager(QObject *parent) : QObject(parent) {}

DataManager* DataManager::instance()
{
    if (!inst) inst = new DataManager;
    return inst;
}

void DataManager::clearAll()
{
    m_root = MessageRoot();
}

MessageRoot& DataManager::getRoot()
{
    return m_root;
}

// ==============================================
// 【核心】生成你要的 JSON 格式
// ==============================================
QJsonObject DataManager::toJson() const
{
    QJsonObject obj;

    obj["id"] = m_root.id;
    obj["name"] = m_root.name;

    QJsonArray dataArr;
    for (const auto& dataItem : m_root.data) {
        QJsonObject d;
        d["code"] = dataItem.code;
        d["name"] = dataItem.name;
        d["dataType"] = dataItem.dataType;
        d["start"] = dataItem.start;
        d["length"] = dataItem.length;
        d["switch_bytbit"] = dataItem.switch_bytbit;

        QJsonArray bytArr;
        for (const auto& b : dataItem.byt) {
            QJsonObject byto;
            byto["code"] = b.code;
            byto["min"] = b.min;
            byto["max"] = b.max;
            byto["unit"] = b.unit;
            byto["Offset"] = b.Offset;
            byto["factor"] = b.factor;
            byto["switch_result"] = b.switch_result;
            byto["result"] = b.result;
            bytArr.append(byto);
        }

        QJsonArray bitArr;
        for (const auto& bit : dataItem.bit) {
            QJsonObject bobj;
            bobj["name"] = bit.name;
            bobj["bit_start"] = bit.bit_start;
            bobj["bit_length"] = bit.bit_length;

            QJsonArray msgArr;
            for (const auto& msg : bit.Message) {
                QJsonObject mobj;
                mobj["code"] = msg.code;
                mobj["min"] = msg.min;
                mobj["max"] = msg.max;
                mobj["unit"] = msg.unit;
                mobj["Offset"] = msg.Offset;
                mobj["factor"] = msg.factor;
                mobj["switch_result"] = msg.switch_result;
                mobj["result"] = msg.result;
                msgArr.append(mobj);
            }
            bobj["Message"] = msgArr;
            bitArr.append(bobj);
        }

        d["byt"] = bytArr;
        d["bit"] = bitArr;
        dataArr.append(d);
    }

    obj["data"] = dataArr;
    return obj;
}

void DataManager::saveJsonFile(const QString& filePath)
{
    QString path = filePath;
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(nullptr, "保存", "out.json", "JSON (*.json)");
        if (path.isEmpty()) return;
    }

    QFile f(path);
    if (!f.open(QFile::WriteOnly | QFile::Text)) return;

    QJsonDocument doc(toJson());
    f.write(doc.toJson(QJsonDocument::Indented));
    f.close();
}
