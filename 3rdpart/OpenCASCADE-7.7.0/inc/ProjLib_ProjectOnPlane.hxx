#ifndef _ProjLib_ProjectOnPlane_HeaderFile
#define _ProjLib_ProjectOnPlane_HeaderFile

#include <Adaptor3d_Curve.hxx>
#include <gp_Ax3.hxx>
#include <gp_Dir.hxx>
#include <GeomAbs_CurveType.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <Adaptor3d_Curve.hxx>
#include <GeomAbs_Shape.hxx>
#include <TColStd_Array1OfReal.hxx>

class gp_Pnt;
class gp_Vec;
class gp_Lin;
class gp_Circ;
class gp_Elips;
class gp_Hypr;
class gp_Parab;
class Geom_BezierCurve;
class Geom_BSplineCurve;

//! 该类用于将三维曲线投影到一个平面上，投影结果仍是一条三维曲线。
//!
//! 你可以要求投影后的曲线与原始曲线具有相同的参数化方式。
//!
//! 投影可以沿着任何不与平面平行的方向进行。
class ProjLib_ProjectOnPlane : public Adaptor3d_Curve {
public:

  // 定义标准内存分配
  DEFINE_STANDARD_ALLOC

    //! 空构造函数
    // 标准导出函数
    Standard_EXPORT ProjLib_ProjectOnPlane();

  //! 投影将垂直于由 Ax3 <Pl> 定义的平面
  // 标准导出函数
  Standard_EXPORT ProjLib_ProjectOnPlane(const gp_Ax3& Pl);

  //! 投影将沿着方向 <D> 进行到由 Ax3 <Pl> 定义的平面上
  //! 如果方向 <D> 与平面 <Pl> 平行，将抛出异常
  // 标准导出函数
  Standard_EXPORT ProjLib_ProjectOnPlane(const gp_Ax3& Pl, const gp_Dir& D);

  //! 浅拷贝适配器
  // 标准导出函数
  Standard_EXPORT virtual Handle(Adaptor3d_Curve) ShallowCopy() const Standard_OVERRIDE;

  //! 设置曲线并执行投影操作
  //! 如果 <KeepParametrization> 为 true，投影后的曲线 <PC> 的参数化方式
  //! 将与初始曲线 <C> 的参数化方式相同，即对于每个 u 都有 proj(C(u)) = PC(u)
  //! 否则，参数化方式可能会改变
  // 标准导出函数
  Standard_EXPORT void Load(const Handle(Adaptor3d_Curve)& C, const Standard_Real Tolerance,
    const Standard_Boolean KeepParametrization = Standard_True);

  //! 获取投影平面
  // 标准导出函数
  Standard_EXPORT const gp_Ax3& GetPlane() const;

  //! 获取投影方向
  // 标准导出函数
  Standard_EXPORT const gp_Dir& GetDirection() const;

  //! 获取原始曲线
  // 标准导出函数
  Standard_EXPORT const Handle(Adaptor3d_Curve)& GetCurve() const;

  //! 获取投影结果曲线
  // 标准导出函数
  Standard_EXPORT const Handle(GeomAdaptor_Curve)& GetResult() const;

  //! 获取曲线的起始参数
  // 标准导出函数
  Standard_EXPORT Standard_Real FirstParameter() const Standard_OVERRIDE;

  //! 获取曲线的终止参数
  // 标准导出函数
  Standard_EXPORT Standard_Real LastParameter() const Standard_OVERRIDE;

  //! 获取曲线的连续性
  // 标准导出函数
  Standard_EXPORT GeomAbs_Shape Continuity() const Standard_OVERRIDE;

  //! 必要时，将曲线分割成连续性为 <S> 的区间，并返回区间数量
  // 标准导出函数
  Standard_EXPORT Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 将连续性为 <S> 的区间的边界参数存储在 <T> 中
  //! 数组 <T> 必须有足够的空间来存储这些参数，即 T.Length() > NbIntervals()
  // 标准导出函数
  Standard_EXPORT void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 返回 <me> 在参数 <First> 和 <Last> 之间的等效曲线，<Tol> 用于检测三维点的重合情况
  //! 如果 <First> >= <Last>
  // 标准导出函数
  Standard_EXPORT Handle(Adaptor3d_Curve) Trim(const Standard_Real First, const Standard_Real Last, const Standard_Real Tol) const Standard_OVERRIDE;

  //! 判断曲线是否闭合
  // 标准导出函数
  Standard_EXPORT Standard_Boolean IsClosed() const Standard_OVERRIDE;

  //! 判断曲线是否为周期性曲线
  // 标准导出函数
  Standard_EXPORT Standard_Boolean IsPeriodic() const Standard_OVERRIDE;

  //! 获取曲线的周期
  // 标准导出函数
  Standard_EXPORT Standard_Real Period() const Standard_OVERRIDE;

  //! 计算曲线上参数为 U 的点
  // 标准导出函数
  Standard_EXPORT gp_Pnt Value(const Standard_Real U) const Standard_OVERRIDE;

  //! 计算曲线上参数为 U 的点
  // 标准导出函数
  Standard_EXPORT void D0(const Standard_Real U, gp_Pnt& P) const Standard_OVERRIDE;

  //! 计算曲线上参数为 U 的点及其一阶导数
  //! 如果当前区间的连续性不是 C1，将抛出异常
  // 标准导出函数
  Standard_EXPORT void D1(const Standard_Real U, gp_Pnt& P, gp_Vec& V) const Standard_OVERRIDE;

  //! 返回参数为 U 的点、一阶导数和二阶导数
  //! 如果当前区间的连续性不是 C2，将抛出异常
  // 标准导出函数
  Standard_EXPORT void D2(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2) const Standard_OVERRIDE;

  //! 返回参数为 U 的点、一阶导数、二阶导数和三阶导数
  //! 如果当前区间的连续性不是 C3，将抛出异常
  // 标准导出函数
  Standard_EXPORT void D3(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2, gp_Vec& V3) const Standard_OVERRIDE;

  //! 返回指定阶数 N 的导数值
  //! 如果当前区间的连续性不是 CN，将抛出异常
  //! 如果 N < 1，将抛出异常
  // 标准导出函数
  Standard_EXPORT gp_Vec DN(const Standard_Real U, const Standard_Integer N) const Standard_OVERRIDE;

  //! 返回与实际空间分辨率 <R3d> 对应的参数分辨率
  // 标准导出函数
  Standard_EXPORT Standard_Real Resolution(const Standard_Real R3d) const Standard_OVERRIDE;

  //! 返回当前区间内曲线的类型：直线、圆、椭圆、双曲线、抛物线、贝塞尔曲线、B 样条曲线、其他曲线
  // 标准导出函数
  Standard_EXPORT GeomAbs_CurveType GetType() const Standard_OVERRIDE;

  //! 获取曲线为直线时的直线对象
  // 标准导出函数
  Standard_EXPORT gp_Lin Line() const Standard_OVERRIDE;

  //! 获取曲线为圆时的圆对象
  // 标准导出函数
  Standard_EXPORT gp_Circ Circle() const Standard_OVERRIDE;

  //! 获取曲线为椭圆时的椭圆对象
  // 标准导出函数
  Standard_EXPORT gp_Elips Ellipse() const Standard_OVERRIDE;

  //! 获取曲线为双曲线时的双曲线对象
  // 标准导出函数
  Standard_EXPORT gp_Hypr Hyperbola() const Standard_OVERRIDE;

  //! 获取曲线为抛物线时的抛物线对象
  // 标准导出函数
  Standard_EXPORT gp_Parab Parabola() const Standard_OVERRIDE;

  //! 获取曲线的次数
  // 标准导出函数
  Standard_EXPORT Standard_Integer Degree() const Standard_OVERRIDE;

  //! 判断曲线是否为有理曲线
  // 标准导出函数
  Standard_EXPORT Standard_Boolean IsRational() const Standard_OVERRIDE;

  //! 获取曲线的控制点数量
  // 标准导出函数
  Standard_EXPORT Standard_Integer NbPoles() const Standard_OVERRIDE;

  //! 获取曲线的节点数量
  // 标准导出函数
  Standard_EXPORT Standard_Integer NbKnots() const Standard_OVERRIDE;

  //! 警告！这不会复制贝塞尔曲线：如果你想修改曲线，请自己进行复制
  //! 此外，它不会将曲面裁剪到 myFirst/Last
  // 标准导出函数
  Standard_EXPORT Handle(Geom_BezierCurve) Bezier() const Standard_OVERRIDE;

  //! 警告！这不会复制 B 样条曲线：如果你想修改曲线，请自己进行复制
  //! 此外，它不会将曲面裁剪到 myFirst/Last
  // 标准导出函数
  Standard_EXPORT Handle(Geom_BSplineCurve) BSpline() const Standard_OVERRIDE;

protected:

  //! 获取裁剪后的投影结果
  void GetTrimmedResult(const Handle(Geom_Curve)& theProjCurve);

  //! 通过顶点构建抛物线
  Standard_Boolean BuildParabolaByApex(Handle(Geom_Curve)& theGeomParabolaPtr);

  //! 通过顶点构建双曲线
  Standard_Boolean BuildHyperbolaByApex(Handle(Geom_Curve)& theGeomParabolaPtr);

  //! 通过近似方法构建曲线
  void BuildByApprox(const Standard_Real theLimitParameter);

private:

  // 原始曲线
  Handle(Adaptor3d_Curve) myCurve;
  // 投影平面
  gp_Ax3 myPlane;
  // 投影方向
  gp_Dir myDirection;
  // 是否保持参数化
  Standard_Boolean myKeepParam;
  // 起始参数
  Standard_Real myFirstPar;
  // 终止参数
  Standard_Real myLastPar;
  // 公差
  Standard_Real myTolerance;
  // 曲线类型
  GeomAbs_CurveType myType;
  // 投影结果曲线
  Handle(GeomAdaptor_Curve) myResult;
  // 是否为近似结果
  Standard_Boolean myIsApprox;
};

#endif // _ProjLib_ProjectOnPlane_HeaderFile