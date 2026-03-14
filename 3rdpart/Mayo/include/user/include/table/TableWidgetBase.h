
#pragma once
#include <QTableWidget>

namespace AudeX {
class TableWidgetBase : public QTableWidget {
public:
    TableWidgetBase(QWidget *parent = nullptr) : QTableWidget(parent) {}

    std::vector<int> getSelectRowIndexs() const {
        std::vector<int> v;
        QList<QTableWidgetSelectionRange> ranges = selectedRanges();
        for (int i = 0; i < ranges.size(); i++) {
            for (int j = ranges[i].topRow(); j <= ranges[i].bottomRow(); j++) {
                v.push_back(j);
            }
        }
        return v;
    }
};
}
