#ifndef _Approx_SweepApproximation_HeaderFile
#define _Approx_SweepApproximation_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Integer.hxx>
#include <TColgp_HArray2OfPnt.hxx>
#include <TColStd_HArray2OfReal.hxx>
#include <TColStd_HArray1OfReal.hxx>
#include <TColStd_HArray1OfInteger.hxx>
#include <TColgp_SequenceOfArray1OfPnt2d.hxx>
#include <Approx_HArray1OfGTrsf2d.hxx>
#include <gp_Vec.hxx>
#include <TColgp_HArray1OfPnt.hxx>
#include <TColgp_HArray1OfPnt2d.hxx>
#include <TColgp_HArray1OfVec.hxx>
#include <TColgp_HArray1OfVec2d.hxx>
#include <GeomAbs_Shape.hxx>
#include <AdvApprox_EvaluatorFunction.hxx>
#include <TColgp_Array2OfPnt.hxx>
#include <TColStd_Array2OfReal.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <Standard_OStream.hxx>
class Approx_SweepFunction;
class AdvApprox_Cutting;

//! 对由截面规律定义的曲面 S(u,v)（以及可能关联的二维曲线）进行逼近
//!
//! 该曲面由函数 F(u, v) 定义，其中 Ft(u) = F(u, t) 是一条B样条曲线。
//! 要使用此算法，您必须将 Ft(u) 实现为 Approx_SweepFunction 的派生类。
//! 此算法可用于混合、扫描等操作。
class Approx_SweepApproximation {
public:

  DEFINE_STANDARD_ALLOC

    Standard_EXPORT Approx_SweepApproximation(const Handle(Approx_SweepFunction)& Func);

  //! 执行逼近操作
  //! [First, Last] : 逼近区间
  //! Tol3d : 曲面逼近的容差
  //! Tol2d : 用于执行曲线逼近的容差
  //! 通常二维曲线会使用支持曲面上的分辨率给出的容差进行逼近，
  //! 但如果此容差太大，则使用 Tol2d。
  //! TolAngular : 控制截面规律上的切线与逼近曲面上等v线切线之间角度的容差（弧度）
  //! Continuity : 曲面上v方向期望的连续性
  //! Degmax     : 曲面上v方向所需的最大次数
  //! Segmax     : 曲面上v方向所需的最大段数
  //! 警告 : 只有当 Ft 是 Ci 连续时，才能获得 Ci 连续性
  Standard_EXPORT void Perform(const Standard_Real First, const Standard_Real Last,
    const Standard_Real Tol3d, const Standard_Real BoundTol, const Standard_Real Tol2d,
    const Standard_Real TolAngular, const GeomAbs_Shape Continuity = GeomAbs_C0,
    const Standard_Integer Degmax = 11, const Standard_Integer Segmax = 50);

  //! 来自 AdvApprox 的 EvaluatorFunction
  Standard_EXPORT Standard_Integer Eval(const Standard_Real Parameter,
    const Standard_Integer DerivativeRequest, const Standard_Real First, const Standard_Real Last,
    Standard_Real& Result);

  //! 返回是否已获得结果
  Standard_Boolean IsDone() const;

  Standard_EXPORT void SurfShape(Standard_Integer& UDegree, Standard_Integer& VDegree, Standard_Integer& NbUPoles, Standard_Integer& NbVPoles, Standard_Integer& NbUKnots, Standard_Integer& NbVKnots) const;

  Standard_EXPORT void Surface(TColgp_Array2OfPnt& TPoles, TColStd_Array2OfReal& TWeights, TColStd_Array1OfReal& TUKnots, TColStd_Array1OfReal& TVKnots, TColStd_Array1OfInteger& TUMults, TColStd_Array1OfInteger& TVMults) const;

  Standard_Integer UDegree() const;

  Standard_Integer VDegree() const;

  const TColgp_Array2OfPnt& SurfPoles() const;

  const TColStd_Array2OfReal& SurfWeights() const;

  const TColStd_Array1OfReal& SurfUKnots() const;

  const TColStd_Array1OfReal& SurfVKnots() const;

  const TColStd_Array1OfInteger& SurfUMults() const;

  const TColStd_Array1OfInteger& SurfVMults() const;

  //! 返回曲面逼近中的最大误差
  Standard_EXPORT Standard_Real MaxErrorOnSurf() const;

  //! 返回曲面逼近中的平均误差
  Standard_EXPORT Standard_Real AverageErrorOnSurf() const;

  Standard_Integer NbCurves2d() const;

  Standard_EXPORT void Curves2dShape(Standard_Integer& Degree, Standard_Integer& NbPoles, Standard_Integer& NbKnots) const;

  Standard_EXPORT void Curve2d(const Standard_Integer Index, TColgp_Array1OfPnt2d& TPoles, TColStd_Array1OfReal& TKnots, TColStd_Array1OfInteger& TMults) const;

  Standard_Integer Curves2dDegree() const;

  const TColgp_Array1OfPnt2d& Curve2dPoles(const Standard_Integer Index) const;

  const TColStd_Array1OfReal& Curves2dKnots() const;

  const TColStd_Array1OfInteger& Curves2dMults() const;

  //! 返回第<Index>条二维曲线逼近的最大误差
  Standard_EXPORT Standard_Real Max2dError(const Standard_Integer Index) const;

  //! 返回第<Index>条二维曲线逼近的平均误差
  Standard_EXPORT Standard_Real Average2dError(const Standard_Integer Index) const;

  //! 返回第<Index>条二维曲线在曲面上的最大三维误差
  Standard_EXPORT Standard_Real TolCurveOnSurf(const Standard_Integer Index) const;

  //! 显示逼近信息
  Standard_EXPORT void Dump(Standard_OStream& o) const;

protected:

private:

  Standard_EXPORT void Approximation(const Handle(TColStd_HArray1OfReal)& OneDTol, const Handle(TColStd_HArray1OfReal)& TwoDTol, const Handle(TColStd_HArray1OfReal)& ThreeDTol, const Standard_Real BounTol, const Standard_Real First, const Standard_Real Last, const GeomAbs_Shape Continuity, const Standard_Integer Degmax, const Standard_Integer Segmax, const AdvApprox_EvaluatorFunction& TheApproxFunction, const AdvApprox_Cutting& TheCuttingTool);

  Standard_EXPORT Standard_Boolean D0(const Standard_Real Param, const Standard_Real First, const Standard_Real Last, Standard_Real& Result);

  Standard_EXPORT Standard_Boolean D1(const Standard_Real Param, const Standard_Real First, const Standard_Real Last, Standard_Real& Result);

  Standard_EXPORT Standard_Boolean D2(const Standard_Real Param, const Standard_Real First, const Standard_Real Last, Standard_Real& Result);

  Handle(Approx_SweepFunction) myFunc;
  Standard_Boolean done;
  Standard_Integer Num1DSS;
  Standard_Integer Num2DSS;
  Standard_Integer Num3DSS;
  Standard_Integer udeg;
  Standard_Integer vdeg;
  Standard_Integer deg2d;
  Handle(TColgp_HArray2OfPnt) tabPoles;
  Handle(TColStd_HArray2OfReal) tabWeights;
  Handle(TColStd_HArray1OfReal) tabUKnots;
  Handle(TColStd_HArray1OfReal) tabVKnots;
  Handle(TColStd_HArray1OfReal) tab2dKnots;
  Handle(TColStd_HArray1OfInteger) tabUMults;
  Handle(TColStd_HArray1OfInteger) tabVMults;
  Handle(TColStd_HArray1OfInteger) tab2dMults;
  TColgp_SequenceOfArray1OfPnt2d seqPoles2d;
  Handle(TColStd_HArray1OfReal) MError1d;
  Handle(TColStd_HArray1OfReal) tab2dError;
  Handle(TColStd_HArray1OfReal) MError3d;
  Handle(TColStd_HArray1OfReal) AError1d;
  Handle(TColStd_HArray1OfReal) Ave2dError;
  Handle(TColStd_HArray1OfReal) AError3d;
  Handle(Approx_HArray1OfGTrsf2d) AAffin;
  Handle(TColStd_HArray1OfReal) COnSurfErr;
  gp_Vec Translation;
  Handle(TColgp_HArray1OfPnt) myPoles;
  Handle(TColgp_HArray1OfPnt2d) myPoles2d;
  Handle(TColStd_HArray1OfReal) myWeigths;
  Handle(TColgp_HArray1OfVec) myDPoles;
  Handle(TColgp_HArray1OfVec) myD2Poles;
  Handle(TColgp_HArray1OfVec2d) myDPoles2d;
  Handle(TColgp_HArray1OfVec2d) myD2Poles2d;
  Handle(TColStd_HArray1OfReal) myDWeigths;
  Handle(TColStd_HArray1OfReal) myD2Weigths;
  Standard_Integer myOrder;
  Standard_Real myParam;
  Standard_Real first;
  Standard_Real last;
};

#include <Approx_SweepApproximation.lxx>

#endif // _Approx_SweepApproximation_HeaderFile