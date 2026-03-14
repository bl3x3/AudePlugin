#pragma once

enum class ADEJointType {
    Fixed,         // 固定关节：无自由度，连接的两个部件完全固连
    Revolute,      // 旋转关节：单旋转自由度，绕指定轴做定轴转动
    Cylindrical,   // 圆柱关节：两个自由度，绕轴旋转+沿轴平动
    Slider,        // 滑动关节：单平动自由度，沿指定轴做直线平动
    Ball,          // 球关节：三个旋转自由度，绕球心做空间任意旋转
    Distance,      // 距离关节：约束两个部件的指定几何元素保持固定距离
    Parallel,      // 平行关节：约束两个部件的指定轴保持平行关系
    Perpendicular, // 垂直关节：约束两个部件的指定轴保持垂直关系
    Angle,         // 角度关节：约束两个部件的相对旋转角度为固定值
    RackPinion,    // 齿轮齿条关节：将旋转运动与直线平动相互转换
    Screw,         // 螺旋关节：单自由度，旋转与平动按固定导程联动（如丝杠螺母）
    Gears,         // 齿轮关节：约束两个齿轮的转速比为固定值
    Belt,          // 带传动关节：通过带轮约束两个部件的旋转运动联动
};

enum class ADEGeometryType {
    Point = 0, // 0维：点几何（空间单点）

    // 1维：边/曲线类几何元素（轴线、曲线、圆弧等）
    Line = 1,   // 1维：直线/轴线
    Curve = 2,  // 1维：任意曲线（非规则曲线）
    Circle = 3, // 1维：圆形/圆弧（规则闭合曲线）

    // 2维：面/曲面类几何元素（平面、二次曲面等）
    Place = 4,    // 2维：平面（无限大平面）
    Cylinder = 5, // 2维：圆柱面
    Sphere = 6,   // 2维：球面
    Cone = 7,     // 2维：圆锥面
    Torus = 8,    // 2维：环面（甜甜圈型曲面）
};

enum class ADEJointDistanceType {
    None,
    // 同维度几何组合：0维-0维
    PointPoint, // 点-点 距离约束：两个点几何保持固定直线距离

    // 同维度几何组合：1维-1维
    LineLine,     // 线-线 距离约束：两条直线/轴线保持固定最短距离
    LineCircle,   // 线-圆 距离约束：直线与圆形/圆弧保持固定最短距离
    CircleCircle, // 圆-圆 距离约束：两个圆形/圆弧保持固定最短距离

    // 同维度几何组合：2维-2维
    PlanePlane,       // 平面-平面 距离约束：两个平面保持固定平行距离
    PlaneCylinder,    // 平面-圆柱面 距离约束
    PlaneSphere,      // 平面-球面 距离约束
    PlaneCone,        // 平面-圆锥面 距离约束
    PlaneTorus,       // 平面-环面 距离约束
    CylinderCylinder, // 圆柱面-圆柱面 距离约束
    CylinderSphere,   // 圆柱面-球面 距离约束
    CylinderCone,     // 圆柱面-圆锥面 距离约束
    CylinderTorus,    // 圆柱面-环面 距离约束
    ConeCone,         // 圆锥面-圆锥面 距离约束
    ConeTorus,        // 圆锥面-环面 距离约束
    ConeSphere,       // 圆锥面-球面 距离约束
    TorusTorus,       // 环面-环面 距离约束
    TorusSphere,      // 环面-球面 距离约束
    SphereSphere,     // 球面-球面 距离约束

    // 跨维度几何组合：0维-2维
    PointPlane,    // 点-平面 距离约束：点到平面的垂直距离保持固定
    PointCylinder, // 点-圆柱面 距离约束：点到圆柱面的最短距离保持固定
    PointSphere,   // 点-球面 距离约束
    PointCone,     // 点-圆锥面 距离约束
    PointTorus,    // 点-环面 距离约束

    // 跨维度几何组合：1维-2维
    LinePlane,    // 线-平面 距离约束：直线到平面的最短距离保持固定
    LineCylinder, // 线-圆柱面 距离约束
    LineSphere,   // 线-球面 距离约束
    LineCone,     // 线-圆锥面 距离约束
    LineTorus,    // 线-环面 距离约束

    // 跨维度几何组合：1维-2维（曲线子类）
    CurvePlane,    // 曲线-平面 距离约束
    CurveCylinder, // 曲线-圆柱面 距离约束
    CurveSphere,   // 曲线-球面 距离约束
    CurveCone,     // 曲线-圆锥面 距离约束
    CurveTorus,    // 曲线-环面 距离约束

    // 跨维度几何组合：0维-1维
    PointLine,  // 点-线 距离约束：点到直线的垂直距离保持固定
    PointCurve, // 点-曲线 距离约束：点到曲线的最短距离保持固定

    Other, // 兜底类型：未定义/不支持的几何组合方式，避免枚举值越界
};