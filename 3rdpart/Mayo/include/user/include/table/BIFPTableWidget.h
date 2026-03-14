#pragma once
#include "TableWidgetBase.h"
#include <vector>
#include <memory>
#include <qitemdelegate.h>

class IntFeatPairPrim;
namespace AudeX {

class BIFPTablewidget : public TableWidgetBase {
    enum class ColumnName {
        // 类型
        TYPE,
        // 名称
        NAME,
        // 特征ID
        FEAT_ID,
        // 约束类型
        CNT_TYPE,
        // 约束方向
        CNT_ORIENT,
        // 约束值
        CNT_VALUE,
        // 间隙
        CLEARANCE,
        // 连接器
        CONNECTOR,
        // 定位器
        LOCATOR,
        // 方向性
        DIRECTIVITY,
    };
    void initTableHeader(QTableWidget *tableWidget);

public:
    explicit BIFPTablewidget(QWidget *parent = nullptr);

    ~BIFPTablewidget() = default;

    void appendBIFP(std::shared_ptr<IntFeatPairPrim> BIFP);

    void refresh();
    void reset() {
        _BIFPs.clear();
        refresh();
    }
    std::vector<std::shared_ptr<IntFeatPairPrim>> getSelectBIFPs() const;

private:
    std::vector<std::shared_ptr<IntFeatPairPrim>> _BIFPs;
    bool isExistBIFP(std::shared_ptr<IntFeatPairPrim> BIFP) const;
};

}