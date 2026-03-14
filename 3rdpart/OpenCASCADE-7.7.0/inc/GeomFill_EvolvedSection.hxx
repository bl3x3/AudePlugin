#ifndef _GeomFill_EvolvedSection_HeaderFile
#define _GeomFill_EvolvedSection_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <GeomFill_SectionLaw.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfVec.hxx>
#include <Standard_Integer.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAbs_Shape.hxx>

class Geom_Curve;
class Law_Function;
class Geom_BSplineCurve;
class Geom_BSplineSurface;
class gp_Pnt;

class GeomFill_EvolvedSection;
DEFINE_STANDARD_HANDLE(GeomFill_EvolvedSection, GeomFill_SectionLaw)

//! 定义一个演变截面规律（通过曲线和规律函数控制截面变化）
class GeomFill_EvolvedSection : public GeomFill_SectionLaw {
public:

  //! 使用一条曲线和一个实数规律函数创建截面规律
  Standard_EXPORT GeomFill_EvolvedSection(const Handle(Geom_Curve)& C, const Handle(Law_Function)& L);

  //! 计算参数v = param处的截面（重写基类方法）
  Standard_EXPORT virtual Standard_Boolean D0(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColStd_Array1OfReal& Weigths) Standard_OVERRIDE;

  //! 计算参数v = param处截面在v方向上的一阶导数（重写基类方法）
  //! 注意：仅用于C1或C2近似
  Standard_EXPORT virtual Standard_Boolean D1(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths) Standard_OVERRIDE;

  //! 计算参数v = param处截面在v方向上的二阶导数（重写基类方法）
  //! 注意：仅用于C2近似
  Standard_EXPORT virtual Standard_Boolean D2(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColgp_Array1OfVec& D2Poles, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths, TColStd_Array1OfReal& D2Weigths) Standard_OVERRIDE;

  //! 尽可能返回一个B样条曲面，其等v线即为截面（重写基类方法）
  //! 如果不可能，则返回空曲面。这是默认实现
  Standard_EXPORT virtual Handle(Geom_BSplineSurface) BSplineSurface() const Standard_OVERRIDE;

  //! 获取截面的格式（重写基类方法）
  Standard_EXPORT virtual void SectionShape(Standard_Integer& NbPoles, Standard_Integer& NbKnots, Standard_Integer& Degree) const Standard_OVERRIDE;

  //! 获取截面的节点（重写基类方法）
  Standard_EXPORT virtual void Knots(TColStd_Array1OfReal& TKnots) const Standard_OVERRIDE;

  //! 获取截面的重数（重写基类方法）
  Standard_EXPORT virtual void Mults(TColStd_Array1OfInteger& TMults) const Standard_OVERRIDE;

  //! 返回截面是否为有理的（重写基类方法）
  Standard_EXPORT virtual Standard_Boolean IsRational() const Standard_OVERRIDE;

  //! 返回截面在U方向上是否为周期性的（重写基类方法）
  Standard_EXPORT virtual Standard_Boolean IsUPeriodic() const Standard_OVERRIDE;

  //! 返回规律在V方向上是否为周期性的（重写基类方法）
  Standard_EXPORT virtual Standard_Boolean IsVPeriodic() const Standard_OVERRIDE;

  //! 返回连续性为<S>的区间数量（重写基类方法）
  //! 如果Continuity(me) >= <S>，则可能为1
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 将连续性为<S>的区间边界参数存储在<T>中（重写基类方法）
  //!
  //! 数组必须有足够的空间来容纳这些参数，即T.Length() > NbIntervals()
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 设置函数参数区间的边界（重写基类方法）
  //! 这决定了如果函数不是Cn时这些值处的导数
  Standard_EXPORT virtual void SetInterval(const Standard_Real First, const Standard_Real Last) Standard_OVERRIDE;

  //! 获取函数参数区间的边界（重写基类方法）
  Standard_EXPORT virtual void GetInterval(Standard_Real& First, Standard_Real& Last) const Standard_OVERRIDE;

  //! 获取函数参数域的边界（重写基类方法）
  //! 注意：此域不会被SetValue方法修改
  Standard_EXPORT virtual void GetDomain(Standard_Real& First, Standard_Real& Last) const Standard_OVERRIDE;

  //! 返回与每个极点相关联的公差（重写基类方法）
  //! 用于在近似过程中达到：
  //! BoundTol - 边界处的误差
  //! AngleTol - 边界处的切线误差（弧度）
  //! SurfTol - 曲面内部的误差
  Standard_EXPORT virtual void GetTolerance(const Standard_Real BoundTol, const Standard_Real SurfTol, const Standard_Real AngleTol, TColStd_Array1OfReal& Tol3d) const Standard_OVERRIDE;

  //! 获取曲面的重心（重写基类方法）
  //! 非常粗略的估计就足够了
  //! 此信息对于执行良好条件的有理近似很有用
  //! 注意：仅当<me>是有理的时使用
  Standard_EXPORT virtual gp_Pnt BarycentreOfSurf() const Standard_OVERRIDE;

  //! 返回最大截面的长度（重写基类方法）
  //! 此信息对于G1控制很有用
  //! 注意：值过小会使近似过程变慢
  Standard_EXPORT virtual Standard_Real MaximalSection() const Standard_OVERRIDE;

  //! 计算所有截面中每个极点权重的最小值（重写基类方法）
  //! 此信息对于控制有理近似中的误差很有用
  //! 注意：仅当<me>是有理的时使用
  Standard_EXPORT virtual void GetMinimalWeight(TColStd_Array1OfReal& Weigths) const Standard_OVERRIDE;

  //! 判断规律是否为常数规律（重写基类方法）
  Standard_EXPORT virtual Standard_Boolean IsConstant(Standard_Real& Error) const Standard_OVERRIDE;

  //! 如果<me>是常数规律，返回常数截面（重写基类方法）
  Standard_EXPORT virtual Handle(Geom_Curve) ConstantSection() const Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(GeomFill_EvolvedSection, GeomFill_SectionLaw)

protected:

private:

  Standard_Real First;       // 参数区间起始值
  Standard_Real Last;        // 参数区间结束值
  Handle(Geom_Curve) mySection;    // 基础截面曲线
  Handle(Law_Function) myLaw;      // 控制截面演变的规律函数
  Handle(Law_Function) TLaw;       // 辅助规律函数（可能用于导数计算）
  Handle(Geom_BSplineCurve) myCurve; // 存储截面的B样条曲线表示
};

#endif // _GeomFill_EvolvedSection_HeaderFile