#pragma once

#include <TableWidgetBase.h>
#include <vector>

class IntFeatPairMulti;
namespace AudeX {
class CIFPTableWidget : public TableWidgetBase {
public:
    explicit CIFPTableWidget(QWidget *parent = nullptr);
    void appendCIFP(std::shared_ptr<IntFeatPairMulti>CIFP);
    std::vector<std::shared_ptr<IntFeatPairMulti>> getSelecCIFPs() const;
    void refresh();
    void reset() {
        _CIFPs.clear();
        refresh();
    }


private:
    std::vector<std::shared_ptr<IntFeatPairMulti>> _CIFPs;
    bool isExistCIFP(std::shared_ptr<IntFeatPairMulti> CIFP)const;

};
}