#ifndef _BRepBlend_AppSurface_HeaderFile
#define _BRepBlend_AppSurface_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Approx_SweepApproximation.hxx>
#include <AppBlend_Approx.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_Integer.hxx>
#include <TColgp_Array2OfPnt.hxx>
#include <TColStd_Array2OfReal.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <Standard_OStream.hxx>
class Approx_SweepFunction;

//! 用于逼近过渡曲面。
class BRepBlend_AppSurface : public AppBlend_Approx {
public:

  DEFINE_STANDARD_ALLOC

    //! 对新曲面（以及可能的支撑曲面上的二维曲线）进行逼近。
    //! 通常，二维曲线会使用支撑曲面上的分辨率所给定的公差进行逼近，
    //! 但如果该公差太大，则会使用 Tol2d。
    Standard_EXPORT BRepBlend_AppSurface(const Handle(Approx_SweepFunction)& Funct,
      const Standard_Real First, const Standard_Real Last, const Standard_Real Tol3d,
      const Standard_Real Tol2d, const Standard_Real TolAngular, const GeomAbs_Shape Continuity = GeomAbs_C0, 
      const Standard_Integer Degmax = 11, const Standard_Integer Segmax = 50);

  //! 检查逼近是否完成。
  Standard_Boolean IsDone() const;

  //! 获取曲面的形状信息，包括 U 向次数、V 向次数、U 向极点数量、V 向极点数量、U 向节点数量和 V 向节点数量。
  Standard_EXPORT void SurfShape(Standard_Integer& UDegree, Standard_Integer& VDegree,
    Standard_Integer& NbUPoles, Standard_Integer& NbVPoles, Standard_Integer& NbUKnots, Standard_Integer& NbVKnots) const;

  //! 获取曲面的详细信息，包括极点、权重、U 向节点、V 向节点、U 向节点重数和 V 向节点重数。
  Standard_EXPORT void Surface(TColgp_Array2OfPnt& TPoles, TColStd_Array2OfReal& TWeights,
    TColStd_Array1OfReal& TUKnots, TColStd_Array1OfReal& TVKnots, TColStd_Array1OfInteger& TUMults, 
    TColStd_Array1OfInteger& TVMults) const;

  //! 获取曲面 U 向的次数。
  Standard_Integer UDegree() const;

  //! 获取曲面 V 向的次数。
  Standard_Integer VDegree() const;

  //! 获取曲面的极点。
  const TColgp_Array2OfPnt& SurfPoles() const;

  //! 获取曲面的权重。
  const TColStd_Array2OfReal& SurfWeights() const;

  //! 获取曲面 U 向的节点。
  const TColStd_Array1OfReal& SurfUKnots() const;

  //! 获取曲面 V 向的节点。
  const TColStd_Array1OfReal& SurfVKnots() const;

  //! 获取曲面 U 向节点的重数。
  const TColStd_Array1OfInteger& SurfUMults() const;

  //! 获取曲面 V 向节点的重数。
  const TColStd_Array1OfInteger& SurfVMults() const;

  //! 返回曲面逼近的最大误差。
  Standard_EXPORT Standard_Real MaxErrorOnSurf() const;

  //! 获取二维曲线的数量。
  Standard_Integer NbCurves2d() const;

  //! 获取二维曲线的形状信息，包括次数、极点数量和节点数量。
  Standard_EXPORT void Curves2dShape(Standard_Integer& Degree, Standard_Integer& NbPoles, Standard_Integer& NbKnots) const;

  //! 获取指定索引的二维曲线的详细信息，包括极点、节点和节点重数。
  Standard_EXPORT void Curve2d(const Standard_Integer Index, TColgp_Array1OfPnt2d& TPoles,
    TColStd_Array1OfReal& TKnots, TColStd_Array1OfInteger& TMults) const;

  //! 获取二维曲线的次数。
  Standard_Integer Curves2dDegree() const;

  //! 获取指定索引的二维曲线的极点。
  const TColgp_Array1OfPnt2d& Curve2dPoles(const Standard_Integer Index) const;

  //! 获取二维曲线的节点。
  const TColStd_Array1OfReal& Curves2dKnots() const;

  //! 获取二维曲线节点的重数。
  const TColStd_Array1OfInteger& Curves2dMults() const;

  //! 返回实际达到的三维和二维公差。
  Standard_EXPORT void TolReached(Standard_Real& Tol3d, Standard_Real& Tol2d) const;

  //! 返回指定索引的二维曲线逼近的最大误差。
  Standard_EXPORT Standard_Real Max2dError(const Standard_Integer Index) const;

  //! 返回指定索引的曲面上曲线的公差。
  Standard_EXPORT Standard_Real TolCurveOnSurf(const Standard_Integer Index) const;

  //! 输出逼近的相关信息。
  Standard_EXPORT void Dump(Standard_OStream& o) const;

protected:

private:

  Approx_SweepApproximation approx;
};

#include <BRepBlend_AppSurface.lxx>

#endif // _BRepBlend_AppSurface_HeaderFile
```