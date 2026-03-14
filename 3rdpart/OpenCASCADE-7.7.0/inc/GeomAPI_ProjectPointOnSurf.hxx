#ifndef _GeomAPI_ProjectPointOnSurf_HeaderFile
#define _GeomAPI_ProjectPointOnSurf_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Integer.hxx>
#include <Extrema_ExtPS.hxx>
#include <GeomAdaptor_Surface.hxx>
#include <Extrema_ExtAlgo.hxx>
#include <Extrema_ExtFlag.hxx>
class gp_Pnt;
class Geom_Surface;

//! 该类实现了将一个点正交投影到一个曲面上的所有计算方法。
class GeomAPI_ProjectPointOnSurf {
public:

  DEFINE_STANDARD_ALLOC

    //! 创建一个空对象。可使用 Init 函数进行后续初始化。
    Standard_EXPORT GeomAPI_ProjectPointOnSurf();

  //! 创建点 <P> 在曲面 <Surface> 上的投影
  Standard_EXPORT GeomAPI_ProjectPointOnSurf(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  //! 创建点 <P> 在曲面 <Surface> 上的投影
  //! 创建点 <P> 在曲面 <Surface> 上的投影。解的计算范围为曲面的 [Umin, Usup] [Vmin, Vsup] 域。
  Standard_EXPORT GeomAPI_ProjectPointOnSurf(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Standard_Real Tolerance, const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  Standard_EXPORT GeomAPI_ProjectPointOnSurf(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Standard_Real Umin, const Standard_Real Usup, const Standard_Real Vmin, const Standard_Real Vsup,
    const Standard_Real Tolerance, const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  //! 初始化点 <P> 在曲面 <Surface> 上的投影
  Standard_EXPORT GeomAPI_ProjectPointOnSurf(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Standard_Real Umin, const Standard_Real Usup, const Standard_Real Vmin, const Standard_Real Vsup,
    const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  Standard_EXPORT void Init(const gp_Pnt& P, const Handle(Geom_Surface)& Surface, const Standard_Real Tolerance,
    const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  //! 初始化点 <P> 在曲面 <Surface> 上的投影。解的计算范围为曲面的 [Umin, Usup] [Vmin, Vsup] 域。
  Standard_EXPORT void Init(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  Standard_EXPORT void Init(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Standard_Real Umin, const Standard_Real Usup, const Standard_Real Vmin,
    const Standard_Real Vsup, const Standard_Real Tolerance, const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  //! 初始化多个点在曲面 <Surface> 上的投影。解的计算范围为曲面的 [Umin, Usup] [Vmin, Vsup] 域。
  Standard_EXPORT void Init(const gp_Pnt& P, const Handle(Geom_Surface)& Surface,
    const Standard_Real Umin, const Standard_Real Usup, const Standard_Real Vmin,
    const Standard_Real Vsup, const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  Standard_EXPORT void Init(const Handle(Geom_Surface)& Surface, const Standard_Real Umin,
    const Standard_Real Usup, const Standard_Real Vmin, const Standard_Real Vsup,
    const Standard_Real Tolerance, const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  Standard_EXPORT void Init(const Handle(Geom_Surface)& Surface, const Standard_Real Umin,
    const Standard_Real Usup, const Standard_Real Vmin, const Standard_Real Vsup,
    const Extrema_ExtAlgo Algo = Extrema_ExtAlgo_Grad);

  //! 设置极值搜索算法 - Grad 或 Tree。 <br>
  //! 默认情况下，极值搜索算法初始化为 Grad 算法。
  void SetExtremaAlgo(const Extrema_ExtAlgo theAlgo) {
    myExtPS.SetAlgo(theAlgo);
  }

  //! 设置极值搜索标志 - MIN 或 MAX 或 MINMAX。<br>
  //! 默认情况下，极值搜索设置为搜索 MinMax 解。
  void SetExtremaFlag(const Extrema_ExtFlag theExtFlag) {
    myExtPS.SetFlag(theExtFlag);
  }

  //! 执行点在当前曲面上的投影。
  Standard_EXPORT void Perform(const gp_Pnt& P);

  Standard_EXPORT Standard_Boolean IsDone() const;

  //! 返回计算得到的正交投影点的数量。
  //! 注意：如果投影失败，NbPoints 返回 0。
  Standard_EXPORT Standard_Integer NbPoints() const;
  Standard_EXPORT operator Standard_Integer() const;

  //! 返回曲面上的正交投影点。Index 是计算得到的点的编号。
  //! 异常情况
  //! 如果 Index 不在 [1, NbPoints] 范围内（其中 NbPoints 是解的点的数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT gp_Pnt Point(const Standard_Integer Index) const;

  //! 返回曲面上正交投影点的参数 (U, V)。Index 是计算得到的点的编号。
  //! 异常情况
  //! 如果 Index 不在 [1, NbPoints] 范围内（其中 NbPoints 是解的点的数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT void Parameters(const Standard_Integer Index, Standard_Real& U, Standard_Real& V) const;

  //! 计算点与其在曲面上的正交投影点之间的距离。Index 是计算得到的点的编号。
  //! 异常情况
  //! 如果 Index 不在 [1, NbPoints] 范围内（其中 NbPoints 是解的点的数量），则抛出 Standard_OutOfRange 异常。
  Standard_EXPORT Standard_Real Distance(const Standard_Integer Index) const;

  //! 返回点在曲面上最近的正交投影点。
  //! 异常情况
  //! 如果投影失败，抛出 StdFail_NotDone 异常。
  Standard_EXPORT gp_Pnt NearestPoint() const;
  Standard_EXPORT operator gp_Pnt() const;

  //! 返回点在曲面上最近的计算得到的正交投影点的参数 (U, V)。
  //! 异常情况
  //! 如果投影失败，抛出 StdFail_NotDone 异常。
  Standard_EXPORT void LowerDistanceParameters(Standard_Real& U, Standard_Real& V) const;

  //! 计算点与其在曲面上最近的正交投影点之间的距离。
  //! 异常情况
  //! 如果投影失败，抛出 StdFail_NotDone 异常。
  Standard_EXPORT Standard_Real LowerDistance() const;
  Standard_EXPORT operator Standard_Real() const;

  //! 返回 Extrema 中的算法对象
  const Extrema_ExtPS& Extrema() const;

private:

  Standard_EXPORT void Init();

  Standard_Boolean myIsDone;
  Standard_Integer myIndex;
  Extrema_ExtPS myExtPS;
  GeomAdaptor_Surface myGeomAdaptor;
};

#include <GeomAPI_ProjectPointOnSurf.lxx>

#endif // _GeomAPI_ProjectPointOnSurf_HeaderFile