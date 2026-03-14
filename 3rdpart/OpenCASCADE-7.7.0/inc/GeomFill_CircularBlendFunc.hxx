#ifndef _GeomFill_CircularBlendFunc_HeaderFile
#define _GeomFill_CircularBlendFunc_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <gp_Pnt.hxx>
#include <Standard_Integer.hxx>
#include <Convert_ParameterisationType.hxx>
#include <Approx_SweepFunction.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfVec.hxx>
#include <TColgp_Array1OfVec2d.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAbs_Shape.hxx>

class GeomFill_CircularBlendFunc;
DEFINE_STANDARD_HANDLE(GeomFill_CircularBlendFunc, Approx_SweepFunction)

//! 圆形混合函数，用于通过 Approx 中的 SweepApproximation 进行逼近
class GeomFill_CircularBlendFunc : public Approx_SweepFunction {
public:

  //! 创建一个具有恒定半径和两条引导线的混合。<FShape> 设置圆角曲面的类型。
  //! 默认值为 Convert_TgtThetaOver2（圆的经典 NURBS 表示）。
  //! ChFi3d_QuasiAngular 对应于圆的一种 NURBS 表示，其参数化与圆的参数化相匹配。
  //! ChFi3d_Polynomial 对应于圆的多项式表示。
  Standard_EXPORT GeomFill_CircularBlendFunc(const Handle(Adaptor3d_Curve)& Path,
    const Handle(Adaptor3d_Curve)& Curve1, const Handle(Adaptor3d_Curve)& Curve2,
    const Standard_Real Radius, const Standard_Boolean Polynomial = Standard_False);

  //! 计算 v = param 时的截面
  Standard_EXPORT virtual Standard_Boolean D0(const Standard_Real Param,
    const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfPnt2d& Poles2d, TColStd_Array1OfReal& Weigths) Standard_OVERRIDE;

  //! 计算 v = param 时截面在 v 方向上的一阶导数
  Standard_EXPORT virtual Standard_Boolean D1(const Standard_Real Param,
    const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfVec& DPoles, TColgp_Array1OfPnt2d& Poles2d, TColgp_Array1OfVec2d& DPoles2d,
    TColStd_Array1OfReal& Weigths, TColStd_Array1OfReal& DWeigths) Standard_OVERRIDE;

  //! 计算 v = param 时截面在 v 方向上的二阶导数
  Standard_EXPORT virtual Standard_Boolean D2(const Standard_Real Param,
    const Standard_Real First, const Standard_Real Last, TColgp_Array1OfPnt& Poles,
    TColgp_Array1OfVec& DPoles, TColgp_Array1OfVec& D2Poles, TColgp_Array1OfPnt2d& Poles2d,
    TColgp_Array1OfVec2d& DPoles2d, TColgp_Array1OfVec2d& D2Poles2d, TColStd_Array1OfReal& Weigths,
    TColStd_Array1OfReal& DWeigths, TColStd_Array1OfReal& D2Weigths) Standard_OVERRIDE;

  //! 获取要逼近的二维曲线的数量
  Standard_EXPORT virtual Standard_Integer Nb2dCurves() const Standard_OVERRIDE;

  //! 获取截面的格式
  Standard_EXPORT virtual void SectionShape(Standard_Integer& NbPoles,
    Standard_Integer& NbKnots, Standard_Integer& Degree) const Standard_OVERRIDE;

  //! 获取截面的节点
  Standard_EXPORT virtual void Knots(TColStd_Array1OfReal& TKnots) const Standard_OVERRIDE;

  //! 获取截面的重数
  Standard_EXPORT virtual void Mults(TColStd_Array1OfInteger& TMults) const Standard_OVERRIDE;

  //! 返回截面是否为有理的
  Standard_EXPORT virtual Standard_Boolean IsRational() const Standard_OVERRIDE;

  //! 返回连续性 <S> 的区间数量。如果连续性(本对象) >= <S>，则可能为 1
  Standard_EXPORT virtual Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 将连续性 <S> 的区间边界参数存储在 <T> 中。
  //!
  //! 数组必须有足够的空间来容纳这些参数。即 T.Length() > NbIntervals()
  Standard_EXPORT virtual void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 设置函数的参数区间边界
  //! 如果函数不是 Cn 类，则这将确定这些值处的导数
  Standard_EXPORT virtual void SetInterval(const Standard_Real First, const Standard_Real Last) Standard_OVERRIDE;

  //! 返回逼近时要达到的公差，以满足
  //! BoundTol 边界处的误差
  //! AngleTol 边界处的切线误差（以弧度为单位）
  //! SurfTol 曲面内部的误差
  Standard_EXPORT virtual void GetTolerance(const Standard_Real BoundTol, const Standard_Real SurfTol, const Standard_Real AngleTol, TColStd_Array1OfReal& Tol3d) const Standard_OVERRIDE;

  //! 如果 (本对象) 必须运行数值算法来执行 D0、D1 或 D2，则此函数很有用
  Standard_EXPORT virtual void SetTolerance(const Standard_Real Tol3d, const Standard_Real Tol2d) Standard_OVERRIDE;

  //! 获取曲面的重心。非常粗略的估计就足够了。此信息对于进行条件良好的有理逼近很有用
  Standard_EXPORT virtual gp_Pnt BarycentreOfSurf() const Standard_OVERRIDE;

  //! 返回最大截面的长度。此信息对于进行条件良好的有理逼近很有用
  Standard_EXPORT virtual Standard_Real MaximalSection() const Standard_OVERRIDE;

  //! 计算所有截面每个极点的最小权重值。此信息对于进行条件良好的有理逼近很有用
  Standard_EXPORT virtual void GetMinimalWeight(TColStd_Array1OfReal& Weigths) const Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(GeomFill_CircularBlendFunc, Approx_SweepFunction)

protected:

private:

  //! 离散化函数
  Standard_EXPORT void Discret();

  //! 曲面的重心
  gp_Pnt myBary;
  //! 圆的半径
  Standard_Real myRadius;
  //! 最大角度
  Standard_Real maxang;
  //! 最小角度
  Standard_Real minang;
  //! 最小距离
  Standard_Real distmin;
  //! 路径曲线
  Handle(Adaptor3d_Curve) myPath;
  //! 第一条曲线
  Handle(Adaptor3d_Curve) myCurve1;
  //! 第二条曲线
  Handle(Adaptor3d_Curve) myCurve2;
  //! 转换后的路径曲线
  Handle(Adaptor3d_Curve) myTPath;
  //! 转换后的第一条曲线
  Handle(Adaptor3d_Curve) myTCurve1;
  //! 转换后的第二条曲线
  Handle(Adaptor3d_Curve) myTCurve2;
  //! 截面的次数
  Standard_Integer myDegree;
  //! 节点数量
  Standard_Integer myNbKnots;
  //! 极点数量
  Standard_Integer myNbPoles;
  //! 参数化类型
  Convert_ParameterisationType myTConv;
  //! 是否反转
  Standard_Boolean myreverse;
};

#endif // _GeomFill_CircularBlendFunc_HeaderFile