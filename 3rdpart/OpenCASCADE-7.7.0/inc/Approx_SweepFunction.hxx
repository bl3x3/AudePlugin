#ifndef _Approx_SweepFunction_HeaderFile
#define _Approx_SweepFunction_HeaderFile

#include <Standard.hxx>

#include <Standard_Transient.hxx>
#include <Standard_Real.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfVec.hxx>
#include <TColgp_Array1OfVec2d.hxx>
#include <Standard_Integer.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAbs_Shape.hxx>
class gp_Pnt;

class Approx_SweepFunction;
DEFINE_STANDARD_HANDLE(Approx_SweepFunction, Standard_Transient)

//! 定义由SweepApproximation用于执行扫掠应用的函数
class Approx_SweepFunction : public Standard_Transient {
public:
  //! 计算v = param时的截面
  Standard_EXPORT virtual Standard_Boolean D0(const Standard_Real Param, const Standard_Real First,
    const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfPnt2d& Poles2d, TColStd_Array1OfReal& Weigths) = 0;

  //! 计算截面在v方向上的一阶导数（v = param）
  //! 警告：仅用于C1或C2近似
  Standard_EXPORT virtual Standard_Boolean D1(const Standard_Real Param, const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColgp_Array1OfPnt2d& Poles2d, TColgp_Array1OfVec2d& DPoles2d, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths);

  //! 计算截面在v方向上的二阶导数（v = param）
  //! 警告：仅用于C2近似
  Standard_EXPORT virtual Standard_Boolean D2(const Standard_Real Param, const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColgp_Array1OfVec& D2Poles, TColgp_Array1OfPnt2d& Poles2d, TColgp_Array1OfVec2d& DPoles2d, TColgp_Array1OfVec2d& D2Poles2d, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths, TColStd_Array1OfReal& D2Weigths);

  //! 获取要近似的2D曲线数量
  Standard_EXPORT virtual Standard_Integer Nb2dCurves() const = 0;

  //! 获取截面的格式
  Standard_EXPORT virtual void SectionShape(Standard_Integer& NbPoles, Standard_Integer& NbKnots, Standard_Integer& Degree) const = 0;

  //! 获取截面的节点
  Standard_EXPORT virtual void Knots(TColStd_Array1OfReal& TKnots) const = 0;

  //! 获取截面的重数
  Standard_EXPORT virtual void Mults(TColStd_Array1OfInteger& TMults) const = 0;

  //! 返回截面是否为有理的
  Standard_EXPORT virtual Standard_Boolean IsRational() const = 0;

  //! 返回连续性<S>的区间数量
  //! 如果Continuity(me) >= <S>，则可能为1
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const = 0;

  //! 将连续性<S>的边界参数存储在<T>中
  //! 数组必须有足够的空间来容纳参数，即T.Length() > NbIntervals()
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const = 0;

  //! 设置函数参数区间的边界
  //! 这决定了如果函数不是Cn时这些值的导数
  Standard_EXPORT virtual void SetInterval(const Standard_Real First, const Standard_Real Last) = 0;

  //! 返回子空间2d<Index>中的分辨率
  //! 此信息对于在2D近似中找到良好的容差很有用
  Standard_EXPORT virtual void Resolution(const Standard_Integer Index, const Standard_Real Tol, Standard_Real& TolU, Standard_Real& TolV) const;

  //! 返回近似中要达到的容差以满足
  //! BoundTol 边界处的误差
  //! AngleTol 边界处的切线误差（弧度）
  //! SurfTol 曲面内部的误差
  Standard_EXPORT virtual void GetTolerance(const Standard_Real BoundTol, const Standard_Real SurfTol, const Standard_Real AngleTol, TColStd_Array1OfReal& Tol3d) const = 0;

  //! 如果(me)需要运行数值算法来执行D0、D1或D2，则很有用
  Standard_EXPORT virtual void SetTolerance(const Standard_Real Tol3d, const Standard_Real Tol2d) = 0;

  //! 获取曲面的重心
  //! 非常粗略的估计就足够了
  //! 此信息对于执行良好条件的有理近似很有用
  //! 警告：仅当<me>IsRational时使用
  Standard_EXPORT virtual gp_Pnt BarycentreOfSurf() const;

  //! 返回最大截面的长度
  //! 此信息对于G1控制很有用
  //! 警告：值太小会使近似变慢
  Standard_EXPORT virtual Standard_Real MaximalSection() const;

  //! 计算所有截面中每个极点的最小权重值
  //! 此信息对于控制有理近似中的误差很有用
  //! 警告：仅当<me>IsRational时使用
  Standard_EXPORT virtual void GetMinimalWeight(TColStd_Array1OfReal& Weigths) const;

  DEFINE_STANDARD_RTTIEXT(Approx_SweepFunction, Standard_Transient)

protected:

private:
};

#endif // _Approx_SweepFunction_HeaderFile