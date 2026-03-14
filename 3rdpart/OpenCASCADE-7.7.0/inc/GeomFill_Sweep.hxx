#ifndef _GeomFill_Sweep_HeaderFile
#define _GeomFill_Sweep_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <TColGeom2d_HArray1OfCurve.hxx>
#include <TColStd_HArray2OfReal.hxx>
#include <GeomFill_ApproxStyle.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_Integer.hxx>
class GeomFill_LocationLaw;
class GeomFill_SectionLaw;
class Geom_Surface;
class Geom2d_Curve;

//! 几何扫描算法
class GeomFill_Sweep {
public:

  DEFINE_STANDARD_ALLOC

    Standard_EXPORT GeomFill_Sweep(const Handle(GeomFill_LocationLaw)& Location,
      const Standard_Boolean WithKpart = Standard_True);

  //! 设置参数信息
  //! [<First>, <Last>] 设置要构建的扫描曲面的参数边界。
  //! <SectionFirst>, <SectionLast> 给出在<First>和<Last>处截面规律对应的边界参数
  //!
  //! 扫描曲面S(u,v)上的V等值线由Location(v)和Section(w)定义，其中
  //! w = SectionFirst + (v - First) / (Last-First)
  //! * (SectionLast - SectionFirst)
  //!
  //! 默认情况下w = v，并且First和Last由LocationLaw中存储的First和Last参数给出。
  Standard_EXPORT void SetDomain(const Standard_Real First,
    const Standard_Real Last, const Standard_Real SectionFirst, const Standard_Real SectionLast);

  //! 设置逼近容差
  //! Tol3d : 曲面逼近容差
  //! Tol2d : 用于执行曲线逼近的容差
  //! 通常2d曲线使用<LocationLaw>中定义的分辨率方法给出的容差进行逼近，
  //! 但如果该容差太大，则使用Tol2d。
  //! TolAngular : 控制截面规律上的切线与逼近曲面上v等值线切线之间角度的容差(弧度)
  Standard_EXPORT void SetTolerance(const Standard_Real Tol3d, const Standard_Real BoundTol = 1.0,
    const Standard_Real Tol2d = 1.0e-5, const Standard_Real TolAngular = 1.0);

  //! 设置标志，指示当扫描曲面证明为C0时尝试逼近C1连续曲面
  Standard_EXPORT void SetForceApproxC1(const Standard_Boolean ForceApproxC1);

  //! 如果截面是U等值线则返回true
  //! 当<WithKpart>为True时，在某些情况下可能会产生这种情况。
  Standard_EXPORT Standard_Boolean ExchangeUV() const;

  //! 如果U方向的参数化方向与截面的参数化方向相反则返回true
  //! (如果ExchangeUV为true，则与路径的参数化方向相反)
  Standard_EXPORT Standard_Boolean UReversed() const;

  //! 如果V方向的参数化方向与路径的参数化方向相反则返回true
  //! (如果ExchangeUV为true，则与截面的参数化方向相反)
  Standard_EXPORT Standard_Boolean VReversed() const;

  //! 构建扫描曲面
  //! ApproxStyle定义逼近策略
  //! - GeomFill_Section : 直接逼近组合函数Location X Section
  //! - GeomFill_Location : 逼近位置规律，然后通过逼近的位置规律和截面规律的代数组合构建扫描曲面
  //! 如果Section.Surface()方法有效，则此选项适用。
  //! Continuity : 曲面在v方向所需的连续性
  //! Degmax     : 曲面在v方向所需的最大阶数
  //! Segmax     : 曲面在v方向所需的最大段数
  //!
  //! 如果定义域为无限或未设置轮廓，则抛出异常
  Standard_EXPORT void Build(const Handle(GeomFill_SectionLaw)& Section, const GeomFill_ApproxStyle Methode = GeomFill_Location, const GeomAbs_Shape Continuity = GeomAbs_C2, const Standard_Integer Degmax = 10, const Standard_Integer Segmax = 30);

  //! 判断曲面是否已构建
  Standard_EXPORT Standard_Boolean IsDone() const;

  //! 获取逼近误差
  Standard_EXPORT Standard_Real ErrorOnSurface() const;

  //! 获取限制线上的逼近误差
  Standard_EXPORT void ErrorOnRestriction(const Standard_Boolean IsFirst, Standard_Real& UError, Standard_Real& VError) const;

  //! 获取轨迹上的逼近误差
  Standard_EXPORT void ErrorOnTrace(const Standard_Integer IndexOfTrace, Standard_Real& UError, Standard_Real& VError) const;

  Standard_EXPORT Handle(Geom_Surface) Surface() const;

  Standard_EXPORT Handle(Geom2d_Curve) Restriction(const Standard_Boolean IsFirst) const;

  Standard_EXPORT Standard_Integer NumberOfTrace() const;

  Standard_EXPORT Handle(Geom2d_Curve) Trace(const Standard_Integer IndexOfTrace) const;

protected:

private:

  Standard_EXPORT Standard_Boolean Build2d(const GeomAbs_Shape Continuity, const Standard_Integer Degmax, const Standard_Integer Segmax);

  Standard_EXPORT Standard_Boolean BuildAll(const GeomAbs_Shape Continuity, const Standard_Integer Degmax, const Standard_Integer Segmax);

  Standard_EXPORT Standard_Boolean BuildProduct(const GeomAbs_Shape Continuity, const Standard_Integer Degmax, const Standard_Integer Segmax);

  Standard_EXPORT Standard_Boolean BuildKPart();

  Standard_Real First;
  Standard_Real Last;
  Standard_Real SFirst;
  Standard_Real SLast;
  Standard_Real Tol3d;
  Standard_Real BoundTol;
  Standard_Real Tol2d;
  Standard_Real TolAngular;
  Standard_Real SError;
  Standard_Boolean myForceApproxC1;
  Handle(GeomFill_LocationLaw) myLoc;
  Handle(GeomFill_SectionLaw) mySec;
  Handle(Geom_Surface) mySurface;
  Handle(TColGeom2d_HArray1OfCurve) myCurve2d;
  Handle(TColStd_HArray2OfReal) CError;
  Standard_Boolean done;
  Standard_Boolean myExchUV;
  Standard_Boolean isUReversed;
  Standard_Boolean isVReversed;
  Standard_Boolean myKPart;
};

#endif // _GeomFill_Sweep_HeaderFile