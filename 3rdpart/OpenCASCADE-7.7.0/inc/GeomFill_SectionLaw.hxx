#ifndef _GeomFill_SectionLaw_HeaderFile
#define _GeomFill_SectionLaw_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <Standard_Transient.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfVec.hxx>
#include <Standard_Integer.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAbs_Shape.hxx>
class Geom_BSplineSurface;
class gp_Pnt;
class Geom_Curve;

class GeomFill_SectionLaw;
DEFINE_STANDARD_HANDLE(GeomFill_SectionLaw, Standard_Transient)

//! 用于定义扫描过程中的截面规律
class GeomFill_SectionLaw : public Standard_Transient {
public:

  //! 计算参数v = param处的截面
  Standard_EXPORT virtual Standard_Boolean D0(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColStd_Array1OfReal& Weigths) = 0;

  //! 计算参数v = param处截面在v方向上的一阶导数
  //! 注意：仅用于C1或C2近似
  Standard_EXPORT virtual Standard_Boolean D1(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths);

  //! 计算参数v = param处截面在v方向上的二阶导数
  //! 注意：仅用于C2近似
  Standard_EXPORT virtual Standard_Boolean D2(const Standard_Real Param, TColgp_Array1OfPnt& Poles, TColgp_Array1OfVec& DPoles, TColgp_Array1OfVec& D2Poles, TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths, TColStd_Array1OfReal& D2Weigths);

  //! 尽可能返回一个B样条曲面，其等v线即为截面
  //! 如果不可能，则返回空曲面。这是默认实现
  Standard_EXPORT virtual Handle(Geom_BSplineSurface) BSplineSurface() const;

  //! 获取截面的格式
  Standard_EXPORT virtual void SectionShape(Standard_Integer& NbPoles, Standard_Integer& NbKnots, Standard_Integer& Degree) const = 0;

  //! 获取截面的节点
  Standard_EXPORT virtual void Knots(TColStd_Array1OfReal& TKnots) const = 0;

  //! 获取截面的重数
  Standard_EXPORT virtual void Mults(TColStd_Array1OfInteger& TMults) const = 0;

  //! 返回截面是否为有理的
  Standard_EXPORT virtual Standard_Boolean IsRational() const = 0;

  //! 返回截面在U方向上是否为周期性的
  Standard_EXPORT virtual Standard_Boolean IsUPeriodic() const = 0;

  //! 返回规律在V方向上是否为周期性的
  Standard_EXPORT virtual Standard_Boolean IsVPeriodic() const = 0;

  //! 返回连续性为<S>的区间数量
  //! 如果Continuity(me) >= <S>，则可能为1
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const = 0;

  //! 将连续性为<S>的区间边界参数存储在<T>中
  //!
  //! 数组必须有足够的空间来容纳这些参数，即T.Length() > NbIntervals()
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const = 0;

  //! 设置函数参数区间的边界
  //! 这决定了如果函数不是Cn时这些值处的导数
  Standard_EXPORT virtual void SetInterval(const Standard_Real First, const Standard_Real Last) = 0;

  //! 获取函数参数区间的边界
  Standard_EXPORT virtual void GetInterval(Standard_Real& First, Standard_Real& Last) const = 0;

  //! 获取函数参数域的边界
  //! 注意：此域不会被SetValue方法修改
  Standard_EXPORT virtual void GetDomain(Standard_Real& First, Standard_Real& Last) const = 0;

  //! 返回与每个极点相关联的公差，用于在近似过程中达到：
  //! BoundTol - 边界处的误差
  //! AngleTol - 边界处的切线误差（弧度）
  //! SurfTol - 曲面内部的误差
  Standard_EXPORT virtual void GetTolerance(const Standard_Real BoundTol, const Standard_Real SurfTol, const Standard_Real AngleTol, TColStd_Array1OfReal& Tol3d) const = 0;

  //! 如果(me)需要运行数值算法来执行D0、D1或D2，则很有用
  //! 默认实现不执行任何操作
  Standard_EXPORT virtual void SetTolerance(const Standard_Real Tol3d, const Standard_Real Tol2d);

  //! 获取曲面的重心
  //! 非常粗略的估计就足够了
  //! 此信息对于执行良好条件的有理近似很有用
  //! 注意：仅当<me>是有理的时使用
  Standard_EXPORT virtual gp_Pnt BarycentreOfSurf() const;

  //! 返回最大截面的长度
  //! 此信息对于G1控制很有用
  //! 注意：值过小会使近似过程变慢
  Standard_EXPORT virtual Standard_Real MaximalSection() const = 0;

  //! 计算所有截面中每个极点权重的最小值
  //! 此信息对于控制有理近似中的误差很有用
  //! 注意：仅当<me>是有理的时使用
  Standard_EXPORT virtual void GetMinimalWeight(TColStd_Array1OfReal& Weigths) const;

  //! 判断所有截面是否相等
  Standard_EXPORT virtual Standard_Boolean IsConstant(Standard_Real& Error) const;

  //! 如果me是常数，则返回常数截面的副本
  Standard_EXPORT virtual Handle(Geom_Curve) ConstantSection() const;

  //! 如果所有截面都是圆，具有相同的平面、相同的中心和线性半径变化，则返回True
  //! 默认返回False
  Standard_EXPORT virtual Standard_Boolean IsConicalLaw(Standard_Real& Error) const;

  //! 如果<me>是锥形规律，则返回参数<Param>处的圆形截面
  Standard_EXPORT virtual Handle(Geom_Curve) CirclSection(const Standard_Real Param) const;

  DEFINE_STANDARD_RTTIEXT(GeomFill_SectionLaw, Standard_Transient)

protected:

private:
};

#endif // _GeomFill_SectionLaw_HeaderFile