#pragma once

#include <TableWidgetBase.h>
#include <vector>

class IntFeatPairUnit;
namespace AudeX {
class UIFPTableWidget : public TableWidgetBase {
public:
    explicit UIFPTableWidget(QWidget *parent = nullptr);
    void appendUIFP(std::shared_ptr<IntFeatPairUnit> UIFP);
    std::vector<std::shared_ptr<IntFeatPairUnit>> getSelectUIFPs() const;
    void refresh();
    void reset() {
        _UIFPs.clear();
        refresh();
    }

private:
    std::vector<std::shared_ptr<IntFeatPairUnit>> _UIFPs;
    bool isExistUIFP(std::shared_ptr<IntFeatPairUnit> UIFP) const;


};
}