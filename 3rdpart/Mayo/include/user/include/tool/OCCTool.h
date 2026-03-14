#pragma once
#include <memory>

#include "ADEPoint.h"
#include "ADEAxis.h"
#include "ADEVector.h"
class TopoDS_Shape;
class TopoDS_Face;
namespace AudeX {

struct OCCGeomInfo {
    bool isPlane = false;
    bool isCylinder = false;
    double area = 0.0;

    double redius = 0;

    ADEAxis planeNormal{ { 0, 0, 0 }, { 0, 0, 0 } };

    ADEAxis cylinderAxis{ { 0, 0, 0 }, { 0, 0, 0 } };
    double axisLength = 0;
    bool isCylinderHole = false; // true=孔, false=轴
};

struct OCCGeomSharedEdge {
    int edge1, edge2;
};

namespace OCCTool {

bool AnalyzeShapeGeometry(const TopoDS_Shape& shape, std::shared_ptr<OCCGeomInfo>* geom_info);
bool isHaveShareEdge(const TopoDS_Face& face1, const TopoDS_Face& face2,
    std::shared_ptr<OCCGeomSharedEdge>* geom_info);

bool isHaveVirtualShareEdge(const TopoDS_Shape& shape, const TopoDS_Face& face1, const TopoDS_Face& face2);
double GetShapeVolume(const TopoDS_Shape& myShape);
}

}
