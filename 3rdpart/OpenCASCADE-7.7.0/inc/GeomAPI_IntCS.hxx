#ifndef _GeomAPI_IntCS_HeaderFile
#define _GeomAPI_IntCS_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <IntCurveSurface_HInter.hxx>
#include <Standard_Integer.hxx>
class Geom_Curve;
class Geom_Surface;
class gp_Pnt;

//! 该类实现了计算曲线和曲面之间的交点与相交线段的方法。
class GeomAPI_IntCS {
public:

  DEFINE_STANDARD_ALLOC

    //! 创建一个空对象。可使用 Perform 函数，通过曲线和曲面进一步初始化算法。
    Standard_EXPORT GeomAPI_IntCS();

  //! 计算曲线 C 与曲面 S 的交点。
  //! 警告：
  //! 使用 IsDone 函数来验证交点是否计算成功。
  Standard_EXPORT GeomAPI_IntCS(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S);

  //! 此函数用曲线 C 和曲面 S 初始化算法，并计算 C 与 S 的交点。
  //! 警告：
  //! 使用 IsDone 函数来验证交点是否计算成功。
  Standard_EXPORT void Perform(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S);

  //! 若交点计算成功，则返回 true。
  Standard_EXPORT Standard_Boolean IsDone() const;

  //! 若 IsDone 返回 true，则返回交点的数量。
  //! 否则抛出 NotDone 异常。
  Standard_EXPORT Standard_Integer NbPoints() const;

  //! 在交叉相交的情况下，返回指定索引 <Index> 的交点。
  //! 若计算失败或未进行计算，则抛出 NotDone 异常；
  //! 若 Index 不在 <1..NbPoints> 范围内，则抛出 OutOfRange 异常。
  Standard_EXPORT const gp_Pnt& Point(const Standard_Integer Index) const;

  //! 在交叉相交的情况下，返回计算得到的索引为 Index 的交点在曲线上的参数 W 以及在曲面上的参数 (U, V)。
  //! 异常情况：
  //! 若相交算法失败或未初始化，则抛出 StdFail_NotDone 异常；
  //! 若 Index 不在 [1, NbPoints] 范围内（其中 NbPoints 是计算得到的交点数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT void Parameters(const Standard_Integer Index,
    Standard_Real& U, Standard_Real& V, Standard_Real& W) const;

  //! 在相切相交的情况下，返回计算得到的相交线段的数量。
  //! 异常情况：
  //! 若相交算法失败或未初始化，则抛出 StdFail_NotDone 异常。
  Standard_EXPORT Standard_Integer NbSegments() const;

  //! 在相切相交的情况下，返回计算得到的索引为 Index 的相交线段。
  //! 相交线段是与曲面相切的初始曲线的一部分。
  //! 异常情况：
  //! 若相交算法失败或未初始化，则抛出 StdFail_NotDone 异常；
  //! 若 Index 不在 [1, NbSegments] 范围内（其中 NbSegments 是计算得到的相交线段的数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT Handle(Geom_Curve) Segment(const Standard_Integer Index) const;

  //! 在相切相交的情况下，返回曲线线段在曲面上的第一个点 (U1, V1) 和最后一个点 (U2, V2) 的参数。
  //! Index 是计算得到的相交线段的编号。
  //! 异常情况：
  //! 若相交算法失败或未初始化，则抛出 StdFail_NotDone 异常；
  //! 若 Index 不在 [1, NbSegments] 范围内（其中 NbSegments 是计算得到的相交线段的数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT void Parameters(const Standard_Integer Index,
    Standard_Real& U1, Standard_Real& V1, Standard_Real& U2, Standard_Real& V2) const;

protected:

private:

  Handle(Geom_Curve) myCurve;
  IntCurveSurface_HInter myIntCS;
};

#endif // _GeomAPI_IntCS_HeaderFile