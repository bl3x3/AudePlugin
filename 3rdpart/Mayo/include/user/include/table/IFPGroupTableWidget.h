#pragma once

#include <TableWidgetBase.h>
#include <memory>

class IntFeatPairGroup;
namespace AudeX {
class IFPGroupTableWidget : public TableWidgetBase {
public:
    explicit IFPGroupTableWidget(QWidget *parent = nullptr);

    void setIFPGroup(std::shared_ptr<IntFeatPairGroup> IFPGroup) { _IFPGroup = IFPGroup; }
    void refresh();
    void reset() {
        setIFPGroup(nullptr);
        refresh();
    }

private:
    std::shared_ptr<IntFeatPairGroup> _IFPGroup;
};
}