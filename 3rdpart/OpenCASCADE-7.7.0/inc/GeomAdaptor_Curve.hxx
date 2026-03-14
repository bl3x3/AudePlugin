#ifndef _GeomAdaptor_Curve_HeaderFile
#define _GeomAdaptor_Curve_HeaderFile

#include <Adaptor3d_Curve.hxx>
#include <BSplCLib_Cache.hxx>
#include <Geom_Curve.hxx>
#include <GeomAbs_Shape.hxx>
#include <GeomEvaluator_Curve.hxx>
#include <Standard_NullObject.hxx>
#include <Standard_ConstructionError.hxx>

// 定义标准句柄 GeomAdaptor_Curve，其基类为 Adaptor3d_Curve
DEFINE_STANDARD_HANDLE(GeomAdaptor_Curve, Adaptor3d_Curve)

//! 这个类在 Geom 包中任意曲线所提供的服务，与使用该曲线的算法所要求的曲线服务之间，提供了一个接口。
//! 加载的曲线的创建，曲线是分段 C1 连续的。
//!
//! 用于求值的 B 样条曲线的多项式系数会被缓存，以获得更好的性能。因此，这些求值操作不是线程安全的，需要防止并行求值。
class GeomAdaptor_Curve : public Adaptor3d_Curve {
  // 定义标准的运行时类型信息扩展，基类为 Adaptor3d_Curve
  DEFINE_STANDARD_RTTIEXT(GeomAdaptor_Curve, Adaptor3d_Curve)
public:

  // 构造函数，初始化 myTypeCurve 为 GeomAbs_OtherCurve，myFirst 和 myLast 为 0.0
  GeomAdaptor_Curve() : myTypeCurve(GeomAbs_OtherCurve), myFirst(0.0), myLast(0.0) {}

  // 构造函数，通过传入的 Geom_Curve 句柄加载曲线
  GeomAdaptor_Curve(const Handle(Geom_Curve)& theCurve) {
    Load(theCurve);
  }

  // 构造函数，通过传入的 Geom_Curve 句柄、参数区间的起始值和结束值加载曲线
  // 如果 theUFirst > theULast，则抛出 Standard_ConstructionError 异常
  GeomAdaptor_Curve(const Handle(Geom_Curve)& theCurve,
    const Standard_Real theUFirst,
    const Standard_Real theULast) {
    Load(theCurve, theUFirst, theULast);
  }

  // 浅拷贝适配器，返回 Adaptor3d_Curve 的句柄
  Standard_EXPORT virtual Handle(Adaptor3d_Curve) ShallowCopy() const Standard_OVERRIDE;

  // 重置当前加载的曲线（撤销 Load 操作）
  Standard_EXPORT void Reset();

  // 加载曲线，若传入的曲线句柄为空，则抛出 Standard_NullObject 异常
  void Load(const Handle(Geom_Curve)& theCurve) {
    if (theCurve.IsNull()) { throw Standard_NullObject(); }
    load(theCurve, theCurve->FirstParameter(), theCurve->LastParameter());
  }

  // 加载曲线，若传入的曲线句柄为空，则抛出 Standard_NullObject 异常；若 theUFirst > theULast，则抛出 Standard_ConstructionError 异常
  void Load(const Handle(Geom_Curve)& theCurve,
    const Standard_Real theUFirst,
    const Standard_Real theULast) {
    if (theCurve.IsNull()) { throw Standard_NullObject(); }
    if (theUFirst > theULast) { throw Standard_ConstructionError(); }
    load(theCurve, theUFirst, theULast);
  }

  // 提供一个从 Adaptor 的 Hcurve 继承而来的曲线，这是为了提供易于使用的构造函数而继承的
  const Handle(Geom_Curve)& Curve() const { return myCurve; }

  // 返回曲线的第一个参数值
  virtual Standard_Real FirstParameter() const Standard_OVERRIDE { return myFirst; }

  // 返回曲线的最后一个参数值
  virtual Standard_Real LastParameter() const Standard_OVERRIDE { return myLast; }

  // 返回曲线的连续性
  Standard_EXPORT GeomAbs_Shape Continuity() const Standard_OVERRIDE;

  // 返回连续性为 <S> 的区间数量。如果 Continuity(me) >= <S>，则可能为 1
  Standard_EXPORT Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  // 将界定连续性为 <S> 的区间的参数存储在 <T> 中
  // 数组必须提供足够的空间来容纳这些参数，即 T.Length() > NbIntervals()
  Standard_EXPORT void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  // 返回一个在参数 <First> 和 <Last> 之间与 <me> 等效的曲线。<Tol> 用于测试 3D 点的重合情况
  // 如果 <First> >= <Last>
  Standard_EXPORT Handle(Adaptor3d_Curve) Trim(const Standard_Real First, const Standard_Real Last, const Standard_Real Tol) const Standard_OVERRIDE;

  // 判断曲线是否闭合
  Standard_EXPORT Standard_Boolean IsClosed() const Standard_OVERRIDE;

  // 判断曲线是否周期
  Standard_EXPORT Standard_Boolean IsPeriodic() const Standard_OVERRIDE;

  // 返回曲线的周期
  Standard_EXPORT Standard_Real Period() const Standard_OVERRIDE;

  // 计算参数 U 处的曲线上的点
  Standard_EXPORT gp_Pnt Value(const Standard_Real U) const Standard_OVERRIDE;

  // 计算参数 U 处的点
  Standard_EXPORT void D0(const Standard_Real U, gp_Pnt& P) const Standard_OVERRIDE;

  // 计算参数 U 处的点及其一阶导数
  // 警告：对于 B 样条曲线的特殊情况：
  // 如果曲线在至少 C1 连续的区间内被截断，则在当前区间内计算导数。
  // 否则，在基础曲线上计算导数。
  Standard_EXPORT void D1(const Standard_Real U, gp_Pnt& P, gp_Vec& V) const Standard_OVERRIDE;

  // 返回参数 U 处的点 P、一阶导数 V1 和二阶导数 V2
  // 警告：对于 B 样条曲线的特殊情况：
  // 如果曲线在至少 C2 连续的区间内被截断，则在当前区间内计算导数。
  // 否则，在基础曲线上计算导数。
  Standard_EXPORT void D2(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2) const Standard_OVERRIDE;

  // 返回参数 U 处的点 P、一阶导数 V1、二阶导数 V2 和三阶导数
  // 警告：对于 B 样条曲线的特殊情况：
  // 如果曲线在至少 C3 连续的区间内被截断，则在当前区间内计算导数。
  // 否则，在基础曲线上计算导数。
  Standard_EXPORT void D3(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2, gp_Vec& V3) const Standard_OVERRIDE;

  // 返回导数的向量，其值为导数的阶数 N 对应的导数
  // 警告：对于 B 样条曲线的特殊情况：
  // 如果曲线在连续区间 CN 内被截断，则在当前区间内计算导数。
  // 否则，在基础曲线上计算导数。
  // 如果 N < 1，则抛出异常。
  Standard_EXPORT gp_Vec DN(const Standard_Real U, const Standard_Integer N) const Standard_OVERRIDE;

  // 返回参数分辨率
  Standard_EXPORT Standard_Real Resolution(const Standard_Real R3d) const Standard_OVERRIDE;

  // 返回曲线类型
  virtual GeomAbs_CurveType GetType() const Standard_OVERRIDE { return myTypeCurve; }

  // 返回曲线对应的直线
  Standard_EXPORT gp_Lin Line() const Standard_OVERRIDE;

  // 返回曲线对应的圆
  Standard_EXPORT gp_Circ Circle() const Standard_OVERRIDE;

  // 返回曲线对应的椭圆
  Standard_EXPORT gp_Elips Ellipse() const Standard_OVERRIDE;

  // 返回曲线对应的双曲线
  Standard_EXPORT gp_Hypr Hyperbola() const Standard_OVERRIDE;

  // 返回曲线对应的抛物线
  Standard_EXPORT gp_Parab Parabola() const Standard_OVERRIDE;

  // 这绝不应复制底层曲线来读取相关信息
  Standard_EXPORT Standard_Integer Degree() const Standard_OVERRIDE;

  // 这绝不应复制底层曲线来读取相关信息
  Standard_EXPORT Standard_Boolean IsRational() const Standard_OVERRIDE;

  // 这绝不应复制底层曲线来读取相关信息
  Standard_EXPORT Standard_Integer NbPoles() const Standard_OVERRIDE;

  // 这绝不应复制底层曲线来读取相关信息
  Standard_EXPORT Standard_Integer NbKnots() const Standard_OVERRIDE;

  // 这不会复制贝塞尔曲线：如果你想修改曲线，请自行复制
  // 此外，它不会将曲线修剪到 myFirst/Last。
  Standard_EXPORT Handle(Geom_BezierCurve) Bezier() const Standard_OVERRIDE;

  // 这不会复制 B 样条曲线：如果你想修改曲线，请自行复制
  // 此外，它不会将曲线修剪到 myFirst/Last。
  Standard_EXPORT Handle(Geom_BSplineCurve) BSpline() const Standard_OVERRIDE;

  // 返回偏移曲线
  Standard_EXPORT Handle(Geom_OffsetCurve) OffsetCurve() const Standard_OVERRIDE;

  // 友元类 GeomAdaptor_Surface
  friend class GeomAdaptor_Surface;

private:

  // 返回局部连续性
  Standard_EXPORT GeomAbs_Shape LocalContinuity(const Standard_Real U1, const Standard_Real U2) const;

  // 加载曲线
  Standard_EXPORT void load(const Handle(Geom_Curve)& C, const Standard_Real UFirst, const Standard_Real ULast);

  // 检查参数 theU 是否与 B 样条曲线的起点或终点相关，并返回该点所在区间的起始和结束索引
  Standard_Boolean IsBoundary(const Standard_Real theU, Standard_Integer& theSpanStart, Standard_Integer& theSpanFinish) const;

  // 重建 B 样条曲线的缓存
  // \param theParameter 标识缓存区间的节点轴上的值
  void RebuildCache(const Standard_Real theParameter) const;

private:

  // Geom_Curve 的句柄
  Handle(Geom_Curve) myCurve;
  // 曲线类型
  GeomAbs_CurveType myTypeCurve;
  // 曲线的第一个参数值
  Standard_Real myFirst;
  // 曲线的最后一个参数值
  Standard_Real myLast;

  // B 样条曲线的句柄，用于避免类型转换
  Handle(Geom_BSplineCurve) myBSplineCurve;
  // 用于 B 样条曲线或贝塞尔曲线的缓存数据
  mutable Handle(BSplCLib_Cache) myCurveCache;
  // 计算偏移曲线值的嵌套求值器
  Handle(GeomEvaluator_Curve) myNestedEvaluator;
};

#endif // _GeomAdaptor_Curve_HeaderFile