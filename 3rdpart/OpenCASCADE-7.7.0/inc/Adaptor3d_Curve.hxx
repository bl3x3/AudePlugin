#ifndef _Adaptor3d_Curve_HeaderFile
#define _Adaptor3d_Curve_HeaderFile

#include <gp_Circ.hxx>
#include <gp_Elips.hxx>
#include <gp_Hypr.hxx>
#include <gp_Parab.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <GeomAbs_CurveType.hxx>

class gp_Pnt;
class gp_Vec;
class Geom_BezierCurve;
class Geom_BSplineCurve;
class Geom_OffsetCurve;

// 定义标准句柄 Adaptor3d_Curve，继承自 Standard_Transient
DEFINE_STANDARD_HANDLE(Adaptor3d_Curve, Standard_Transient)

//! 三维曲线的根类，几何算法基于此类曲线进行操作。
//! 一个适配曲线是曲线所提供的服务与使用该曲线的算法所要求的服务之间的接口。
//! 提供了两个派生的具体类：
//! - GeomAdaptor_Curve，用于 Geom 包中的曲线
//! - Adaptor3d_CurveOnSurface，用于 Geom 包中位于曲面上的曲线。
//!
//! 用于计算 B 样条曲线的多项式系数会被缓存起来以提高性能。因此，这些计算不是线程安全的，需要防止并行计算。
class Adaptor3d_Curve : public Standard_Transient {
  // 定义标准的运行时类型识别扩展（RTTIEXT），类型为 Adaptor3d_Curve，基类为 Standard_Transient
  DEFINE_STANDARD_RTTIEXT(Adaptor3d_Curve, Standard_Transient)
public:

  //! 对适配器进行浅拷贝
  // 标准导出函数
  Standard_EXPORT virtual Handle(Adaptor3d_Curve) ShallowCopy() const;

  // 获取曲线的起始参数
  // 标准导出函数
  Standard_EXPORT virtual Standard_Real FirstParameter() const;

  // 获取曲线的终止参数
  // 标准导出函数
  Standard_EXPORT virtual Standard_Real LastParameter() const;

  // 获取曲线的连续性
  // 标准导出函数
  Standard_EXPORT virtual GeomAbs_Shape Continuity() const;

  //! 返回连续性为 <S> 的区间数量。如果 Continuity(me) >= <S>，则可能为 1
  // 标准导出函数
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const;

  //! 将连续性为 <S> 的区间的边界参数存储在 <T> 中。
  //! 数组必须提供足够的空间来容纳这些参数，即 T.Length() > NbIntervals()
  // 标准导出函数
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const;

  //! 返回 <me> 在参数 <First> 和 <Last> 之间的等效曲线。<Tol> 用于检测三维点的重合情况。
  //! 如果 <First> >= <Last>
  // 标准导出函数
  Standard_EXPORT virtual Handle(Adaptor3d_Curve) Trim(const Standard_Real First, const Standard_Real Last, const Standard_Real Tol) const;

  // 判断曲线是否闭合
  // 标准导出函数
  Standard_EXPORT virtual Standard_Boolean IsClosed() const;

  // 判断曲线是否为周期性曲线
  // 标准导出函数
  Standard_EXPORT virtual Standard_Boolean IsPeriodic() const;

  // 获取曲线的周期
  // 标准导出函数
  Standard_EXPORT virtual Standard_Real Period() const;

  //! 计算曲线上参数为 U 的点
  // 标准导出函数
  Standard_EXPORT virtual gp_Pnt Value(const Standard_Real U) const;

  //! 计算曲线上参数为 U 的点
  // 标准导出函数
  Standard_EXPORT virtual void D0(const Standard_Real U, gp_Pnt& P) const;

  //! 计算曲线上参数为 U 的点及其一阶导数
  //! 如果当前区间的连续性不是 C1，将抛出异常
  // 标准导出函数
  Standard_EXPORT virtual void D1(const Standard_Real U, gp_Pnt& P, gp_Vec& V) const;

  //! 返回参数为 U 的点 P、一阶导数 V1 和二阶导数 V2
  //! 如果当前区间的连续性不是 C2，将抛出异常
  // 标准导出函数
  Standard_EXPORT virtual void D2(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2) const;

  //! 返回参数为 U 的点 P、一阶导数、二阶导数和三阶导数
  //! 如果当前区间的连续性不是 C3，将抛出异常
  // 标准导出函数
  Standard_EXPORT virtual void D3(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2, gp_Vec& V3) const;

  //! 返回指定阶数 N 的导数值
  //! 如果当前区间的连续性不是 CN，将抛出异常
  //! 如果 N < 1，将抛出异常
  // 标准导出函数
  Standard_EXPORT virtual gp_Vec DN(const Standard_Real U, const Standard_Integer N) const;

  //! 返回与实际空间分辨率 <R3d> 对应的参数分辨率
  // 标准导出函数
  Standard_EXPORT virtual Standard_Real Resolution(const Standard_Real R3d) const;

  //! 返回当前区间内曲线的类型：直线、圆、椭圆、双曲线、抛物线、贝塞尔曲线、B 样条曲线、其他曲线
  // 标准导出函数
  Standard_EXPORT virtual GeomAbs_CurveType GetType() const;

  // 获取曲线为直线时的直线对象
  // 标准导出函数
  Standard_EXPORT virtual gp_Lin Line() const;

  // 获取曲线为圆时的圆对象
  // 标准导出函数
  Standard_EXPORT virtual gp_Circ Circle() const;

  // 获取曲线为椭圆时的椭圆对象
  // 标准导出函数
  Standard_EXPORT virtual gp_Elips Ellipse() const;

  // 获取曲线为双曲线时的双曲线对象
  // 标准导出函数
  Standard_EXPORT virtual gp_Hypr Hyperbola() const;

  // 获取曲线为抛物线时的抛物线对象
  // 标准导出函数
  Standard_EXPORT virtual gp_Parab Parabola() const;

  // 获取曲线的次数
  // 标准导出函数
  Standard_EXPORT virtual Standard_Integer Degree() const;

  // 判断曲线是否为有理曲线
  // 标准导出函数
  Standard_EXPORT virtual Standard_Boolean IsRational() const;

  // 获取曲线的控制点数量
  // 标准导出函数
  Standard_EXPORT virtual Standard_Integer NbPoles() const;

  // 获取曲线的节点数量
  // 标准导出函数
  Standard_EXPORT virtual Standard_Integer NbKnots() const;

  // 获取曲线为贝塞尔曲线时的贝塞尔曲线对象
  // 标准导出函数
  Standard_EXPORT virtual Handle(Geom_BezierCurve) Bezier() const;

  // 获取曲线为 B 样条曲线时的 B 样条曲线对象
  // 标准导出函数
  Standard_EXPORT virtual Handle(Geom_BSplineCurve) BSpline() const;

  // 获取曲线为偏移曲线时的偏移曲线对象
  // 标准导出函数
  Standard_EXPORT virtual Handle(Geom_OffsetCurve) OffsetCurve() const;

  // 析构函数
  // 标准导出函数
  Standard_EXPORT virtual ~Adaptor3d_Curve();

};

#endif // _Adaptor3d_Curve_HeaderFile