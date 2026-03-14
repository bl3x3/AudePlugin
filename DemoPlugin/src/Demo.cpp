#include "Demo.h"
#include <qdebug.h>
#include "gui/gui_document.h"

#include "BRepPrimAPI_MakeCone.hxx"

int Demo::execute() {

    auto doc = this->currentGuiDocument();
    if (doc) {
        Standard_Real R1 = 50.0;        // 底部半径
        Standard_Real R2 = 0.0;         // 顶部半径（尖顶）
        Standard_Real H = 150.0;        // 高度
        Standard_Real Angle = M_PI / 2; // 圆锥的部分角度（90度）

        TopoDS_Shape partialCone = BRepPrimAPI_MakeCone(R1, R2, H, Angle).Shape();
        auto label = doc->document()->addShape(partialCone, false);
        doc->document()->addEntityTreeNode(label);
    }

    qDebug() << "Demo execute";
    return 0;
}

QString Demo::name() {
    return QString("Demo name");
}

QString Demo::information() {
    return QString("Demo information");
}

QString Demo::icon() {
    return QString(":/icon/icon/setText.svg");
}