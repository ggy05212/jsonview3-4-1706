#include "dragdroptreewidget.h"
#include "DataManager.h"
#include <QMimeData>
#include <QDrag>
#include <QDataStream>
#include <QAbstractItemView>

/**
 * @brief 递归函数：将节点的【完整路径】和【子节点数量】写入数据流
 * @param ds 输出数据流（用于拖拽传输）
 * @param item 当前要处理的节点
 * 功能：只传输节点结构和路径，不传输真实数据，实现数据与界面分离
 */
static void writePathRecursive(QDataStream& ds, QTreeWidgetItem* item) {
    if (!item) return;

    // 拼接节点的完整路径（从顶层到当前节点，如 data/byt/code）
    QString path;
    for (auto p = item; p; p = p->parent())
        path.prepend(p->text(0) + "/");

    // 去掉路径末尾多余的 "/"
    if (path.endsWith("/"))
        path.chop(1);

    // 将【路径】和【子节点数量】序列化到数据流
    ds << path << item->childCount();

    // 递归处理所有子节点
    for (int i = 0; i < item->childCount(); ++i) {
        writePathRecursive(ds, item->child(i));
    }
}

/**
 * @brief 构造函数：初始化可拖拽的树控件
 * @param parent 父控件
 */
dragdroptreewidget::dragdroptreewidget(QWidget* parent) : QTreeWidget(parent) {
    setDragEnabled(true);                    // 启用拖拽功能
    setDropIndicatorShown(true);             // 显示拖拽位置提示线
    setSelectionMode(QAbstractItemView::ExtendedSelection); // 支持多选节点
    setDragDropMode(QAbstractItemView::DragOnly);          // 仅允许拖出，禁止拖入
    initTestData();                          // 构建结构体字段树形菜单
}

/**
 * @brief 初始化树形结构（严格对应 MessageStruct 结构体字段）
 * 作用：纯 UI 展示，不存储任何业务数据，数据统一由 DataManager 管理
 */
void dragdroptreewidget::initTestData() {
    setColumnCount(1);                       // 只显示一列（字段名）
    setHeaderLabel("结构体字段树（可拖放）");  // 表头文字

    // ==================== 根节点字段 ====================
    QTreeWidgetItem *id = new QTreeWidgetItem(this, {"id"});
    QTreeWidgetItem *name = new QTreeWidgetItem(this, {"name"});
    QTreeWidgetItem *data = new QTreeWidgetItem(this, {"data"});

    // ==================== DataItem 子字段 ====================
    new QTreeWidgetItem(data, {"code"});
    new QTreeWidgetItem(data, {"name"});
    new QTreeWidgetItem(data, {"dataType"});
    new QTreeWidgetItem(data, {"start"});
    new QTreeWidgetItem(data, {"length"});
    new QTreeWidgetItem(data, {"switch_bytbit"});

    // ==================== BytItem 子字段 ====================
    QTreeWidgetItem *byt = new QTreeWidgetItem(data, {"byt"});
    new QTreeWidgetItem(byt, {"code"});
    new QTreeWidgetItem(byt, {"min"});
    new QTreeWidgetItem(byt, {"max"});
    new QTreeWidgetItem(byt, {"unit"});
    new QTreeWidgetItem(byt, {"Offset"});
    new QTreeWidgetItem(byt, {"factor"});
    new QTreeWidgetItem(byt, {"switch_result"});
    new QTreeWidgetItem(byt, {"result"});

    // ==================== BitItem 子字段 ====================
    QTreeWidgetItem *bit = new QTreeWidgetItem(data, {"bit"});
    new QTreeWidgetItem(bit, {"name"});
    new QTreeWidgetItem(bit, {"bit_start"});
    new QTreeWidgetItem(bit, {"bit_length"});

    // ==================== BitMessageItem 子字段 ====================
    QTreeWidgetItem *msg = new QTreeWidgetItem(bit, {"Message"});
    new QTreeWidgetItem(msg, {"code"});
    new QTreeWidgetItem(msg, {"min"});
    new QTreeWidgetItem(msg, {"max"});
    new QTreeWidgetItem(msg, {"unit"});
    new QTreeWidgetItem(msg, {"Offset"});
    new QTreeWidgetItem(msg, {"factor"});
    new QTreeWidgetItem(msg, {"switch_result"});
    new QTreeWidgetItem(msg, {"result"});

    expandAll(); // 默认展开所有节点，方便操作
}

/**
 * @brief 重写拖拽启动函数：执行拖拽操作
 * 功能：将选中节点的【路径】打包传输，不传输真实数据
 */
void dragdroptreewidget::startDrag(Qt::DropActions) {
    auto items = selectedItems(); // 获取当前选中的所有节点
    if (items.isEmpty()) return;  // 无选中节点则退出

    QByteArray ba;
    QDataStream ds(&ba, QIODevice::WriteOnly);

    // 写入版本号 + 选中节点数量
    ds << static_cast<quint8>(1) << items.size();
    // 递归写入所有选中节点的路径
    for (auto* item : items)
        writePathRecursive(ds, item);

    // 封装为 MIME 数据，设置自定义格式
    QMimeData* mime = new QMimeData;
    mime->setData("application/x-treewidget-items", ba);

    // 执行拖拽（复制模式）
    QDrag drag(this);
    drag.setMimeData(mime);
    drag.exec(Qt::CopyAction);
}

/**
 * @brief 拖拽移动事件：直接接受，保证拖拽流畅
 */
void dragdroptreewidget::dragMoveEvent(QDragMoveEvent* e) {
    e->accept();
}

/**
 * @brief 放下事件：本控件只负责往外拖，不接收任何拖入
 */
void dragdroptreewidget::dropEvent(QDropEvent* e) {
    e->ignore();
}
