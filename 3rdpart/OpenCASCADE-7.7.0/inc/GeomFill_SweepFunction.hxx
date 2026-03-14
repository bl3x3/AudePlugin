#ifndef _GeomFill_SweepFunction_HeaderFile
#define _GeomFill_SweepFunction_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <gp_Mat.hxx>
#include <gp_Vec.hxx>
#include <Approx_SweepFunction.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfVec.hxx>
#include <TColgp_Array1OfVec2d.hxx>
#include <Standard_Integer.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAbs_Shape.hxx>

class GeomFill_LocationLaw;
class GeomFill_SectionLaw;
class gp_Pnt;

class GeomFill_SweepFunction;
DEFINE_STANDARD_HANDLE(GeomFill_SweepFunction, Approx_SweepFunction)

//! 用于通过 Approx 中的 SweepApproximation 进行逼近的函数。用于构建通用扫掠曲面。
class GeomFill_SweepFunction : public Approx_SweepFunction {
public:

  //! 构造函数，使用给定的截面定律、位置定律、第一个参数、在 S 上的第一个参数以及在 S 上的参数比率来初始化。
  Standard_EXPORT GeomFill_SweepFunction(const Handle(GeomFill_SectionLaw)& Section,
    const Handle(GeomFill_LocationLaw)& Location, const Standard_Real FirstParameter,
    const Standard_Real FirstParameterOnS, const Standard_Real RatioParameterOnS);

  //! 计算 v = param 时的截面。
  Standard_EXPORT virtual Standard_Boolean D0(const Standard_Real Param,
    const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfPnt2d& Poles2d, TColStd_Array1OfReal& Weigths) Standard_OVERRIDE;

  //! 计算 v = param 时截面在 v 方向上的一阶导数。
  Standard_EXPORT virtual Standard_Boolean D1(const Standard_Real Param,
    const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfVec& DPoles, TColgp_Array1OfPnt2d& Poles2d, TColgp_Array1OfVec2d& DPoles2d,
    TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths) Standard_OVERRIDE;

  //! 计算 v = param 时截面在 v 方向上的二阶导数。
  Standard_EXPORT virtual Standard_Boolean D2(const Standard_Real Param, const Standard_Real First,
    const Standard_Real Last, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles,
    TColgp_Array1OfVec& D2Poles, TColgp_Array1OfPnt2d& Poles2d, TColgp_Array1OfVec2d& DPoles2d,
    TColgp_Array1OfVec2d& D2Poles2d, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths,
    TColStd_Array1OfReal& D2Weigths) Standard_OVERRIDE;

  //! 获取要逼近的二维曲线的数量。
  Standard_EXPORT virtual Standard_Integer Nb2dCurves() const Standard_OVERRIDE;

  //! 获取截面的格式。
  Standard_EXPORT virtual void SectionShape(Standard_Integer& NbPoles, Standard_Integer& NbKnots,
    Standard_Integer& Degree) const Standard_OVERRIDE;

  //! 获取截面的节点。
  Standard_EXPORT virtual void Knots(TColStd_Array1OfReal& TKnots) const Standard_OVERRIDE;

  //! 获取截面的重数。
  Standard_EXPORT virtual void Mults(TColStd_Array1OfInteger& TMults) const Standard_OVERRIDE;

  //! 返回截面是否为有理的。
  Standard_EXPORT virtual Standard_Boolean IsRational() const Standard_OVERRIDE;

  //! 返回连续性 <S> 的区间数量。如果连续性(me) >= <S>，则可能为 1。
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 将连续性 <S> 的区间边界参数存储在 <T> 中。
  //!
  //! 数组必须有足够的空间来容纳这些参数。即 T.Length() > NbIntervals()
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 设置函数的参数区间边界。
  //! 如果函数不是 Cn 类，则这将确定这些值处的导数。
  Standard_EXPORT virtual void SetInterval(const Standard_Real First, const Standard_Real Last) Standard_OVERRIDE;

  //! 返回子空间 2d <Index> 中的分辨率。
  //! 此信息对于在二维逼近中找到合适的公差很有用。
  //! 警告：仅在 Nb2dCurve > 0 时使用。
  Standard_EXPORT virtual void Resolution(const Standard_Integer Index, const Standard_Real Tol, Standard_Real& TolU, Standard_Real& TolV) const Standard_OVERRIDE;

  //! 返回逼近时要达到的公差，以满足
  //! BoundTol 边界处的误差
  //! AngleTol 边界处的切线误差（以弧度为单位）
  //! SurfTol 曲面内部的误差。
  Standard_EXPORT virtual void GetTolerance(const Standard_Real BoundTol, const Standard_Real SurfTol, const Standard_Real AngleTol, TColStd_Array1OfReal& Tol3d) const Standard_OVERRIDE;

  //! 如果 (me) 必须运行数值算法来执行 D0、D1 或 D2，则此函数很有用。
  Standard_EXPORT virtual void SetTolerance(const Standard_Real Tol3d, const Standard_Real Tol2d) Standard_OVERRIDE;

  //! 获取曲面的重心。非常粗略的估计就足够了。此信息对于进行条件良好的有理逼近很有用。
  //! 警告：仅在 <me> 为有理时使用。
  Standard_EXPORT virtual gp_Pnt BarycentreOfSurf() const Standard_OVERRIDE;

  //! 返回最大截面的长度。此信息对于进行条件良好的有理逼近很有用。
  Standard_EXPORT virtual Standard_Real MaximalSection() const Standard_OVERRIDE;

  //! 计算所有截面每个极点的最小权重值。此信息对于进行条件良好的有理逼近很有用。
  //! 警告：仅在 <me> 为有理时使用。
  Standard_EXPORT virtual void GetMinimalWeight(TColStd_Array1OfReal& Weigths) const Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(GeomFill_SweepFunction, Approx_SweepFunction)

protected:

private:

  Handle(GeomFill_LocationLaw) myLoc;
  Handle(GeomFill_SectionLaw) mySec;
  Standard_Real myf;
  Standard_Real myfOnS;
  Standard_Real myRatio;
  gp_Mat M;
  gp_Mat DM;
  gp_Mat D2M;
  gp_Vec V;
  gp_Vec DV;
  gp_Vec D2V;
};

#endif // _GeomFill_SweepFunction_HeaderFile