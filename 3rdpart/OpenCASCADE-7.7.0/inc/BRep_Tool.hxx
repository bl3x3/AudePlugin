#ifndef _BRep_Tool_HeaderFile
#define _BRep_Tool_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <GeomAbs_Shape.hxx>
#include <Geom_Surface.hxx>
#include <Geom_Curve.hxx>
#include <Geom2d_Curve.hxx>
#include <gp_Pnt2d.hxx>
#include <gp_Pnt.hxx>
#include <Poly_ListOfTriangulation.hxx>
#include <Poly_Polygon3D.hxx>
#include <Poly_Polygon2D.hxx>
#include <Poly_PolygonOnTriangulation.hxx>
#include <TopAbs_ShapeEnum.hxx>

class TopoDS_Shape;
class TopoDS_Face;
class TopLoc_Location;
class TopoDS_Edge;
class TopoDS_Vertex;

//! 提供访问BRep形状几何信息的类方法
class BRep_Tool {
public:

  DEFINE_STANDARD_ALLOC

    //! 判断形状是否闭合
    //! - 对于壳：无自由边界边返回True
    //! - 对于线框：无自由端点返回True
    //! - 对于边：顶点重合返回True
    //! - 其他类型：直接返回S.Closed()
    Standard_EXPORT static Standard_Boolean IsClosed(const TopoDS_Shape& S);

  //! 获取面的几何曲面及位置
  Standard_EXPORT static const Handle(Geom_Surface)& Surface(const TopoDS_Face& F, TopLoc_Location& L);

  //! 获取面的几何曲面（自动处理位置变换）
  Standard_EXPORT static Handle(Geom_Surface) Surface(const TopoDS_Face& F);

  //! 根据网格用途获取面的三角剖分
  //! @param theFace [in] 输入面
  //! @param theLocation [out] 面的位置
  //! @param theMeshPurpose [in] 网格用途（默认：无）
  //! @return 匹配用途的三角剖分，无匹配时返回活动剖分
  Standard_EXPORT static const Handle(Poly_Triangulation)& Triangulation(const TopoDS_Face& theFace, TopLoc_Location& theLocation,
    const Poly_MeshPurpose theMeshPurpose = Poly_MeshPurpose_NONE);

  //! 获取面的所有三角剖分
  //! @param theFace [in] 输入面
  //! @param theLocation [out] 面的位置
  //! @return 所有可用的三角剖分列表
  Standard_EXPORT static const Poly_ListOfTriangulation& Triangulations(const TopoDS_Face& theFace, TopLoc_Location& theLocation);

  //! 获取面的公差
  Standard_EXPORT static Standard_Real Tolerance(const TopoDS_Face& F);

  //! 获取面的自然约束标志
  Standard_EXPORT static Standard_Boolean NaturalRestriction(const TopoDS_Face& F);

  //! 判断面是否具有几何曲面
  Standard_EXPORT static Standard_Boolean IsGeometric(const TopoDS_Face& F);

  //! 判断边是否具有几何曲线（3D曲线或曲面上的曲线）
  Standard_EXPORT static Standard_Boolean IsGeometric(const TopoDS_Edge& E);

  //! 获取边的3D曲线及参数范围
  Standard_EXPORT static const Handle(Geom_Curve)& Curve(const TopoDS_Edge& E, TopLoc_Location& L, Standard_Real& First, Standard_Real& Last);

  //! 获取边的3D曲线（自动处理位置变换）
  Standard_EXPORT static Handle(Geom_Curve) Curve(const TopoDS_Edge& E, Standard_Real& First, Standard_Real& Last);

  //! 获取边的3D多边形表示
  Standard_EXPORT static const Handle(Poly_Polygon3D)& Polygon3D(const TopoDS_Edge& E, TopLoc_Location& L);

  //! 获取边上的二维曲线（曲面上的参数曲线）
  //! @param theIsStored [out] 曲线是否存储在边中（可选）
  Standard_EXPORT static Handle(Geom2d_Curve) CurveOnSurface(const TopoDS_Edge& E,
    const TopoDS_Face& F,
    Standard_Real& First,
    Standard_Real& Last,
    Standard_Boolean* theIsStored = NULL);

  //! 获取边上的二维曲线（曲面上的参数曲线）
  //! @param theIsStored [out] 曲线是否存储在边中（可选）
  Standard_EXPORT static Handle(Geom2d_Curve) CurveOnSurface(const TopoDS_Edge& E,
    const Handle(Geom_Surface)& S,
    const TopLoc_Location& L,
    Standard_Real& First,
    Standard_Real& Last,
    Standard_Boolean* theIsStored = NULL);

  //! 投影边到平面生成二维曲线（仅适用于平面曲面）
  Standard_EXPORT static Handle(Geom2d_Curve) CurveOnPlane(const TopoDS_Edge& E,
    const Handle(Geom_Surface)& S,
    const TopLoc_Location& L,
    Standard_Real& First,
    Standard_Real& Last);

  //! 获取边上的二维曲线信息（曲面及位置）
  Standard_EXPORT static void CurveOnSurface(const TopoDS_Edge& E, Handle(Geom2d_Curve)& C, Handle(Geom_Surface)& S, TopLoc_Location& L, Standard_Real& First, Standard_Real& Last);

  //! 获取边上指定索引的二维曲线信息
  Standard_EXPORT static void CurveOnSurface(const TopoDS_Edge& E, Handle(Geom2d_Curve)& C, Handle(Geom_Surface)& S, TopLoc_Location& L, Standard_Real& First, Standard_Real& Last, const Standard_Integer Index);

  //! 获取边上的二维多边形（曲面上的参数多边形）
  Standard_EXPORT static Handle(Poly_Polygon2D) PolygonOnSurface(const TopoDS_Edge& E, const TopoDS_Face& F);

  //! 获取边上的二维多边形（曲面上的参数多边形）
  Standard_EXPORT static Handle(Poly_Polygon2D) PolygonOnSurface(const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L);

  //! 获取边上的二维多边形信息（曲面及位置）
  Standard_EXPORT static void PolygonOnSurface(const TopoDS_Edge& E, Handle(Poly_Polygon2D)& C, Handle(Geom_Surface)& S, TopLoc_Location& L);

  //! 获取边上指定索引的二维多边形信息
  Standard_EXPORT static void PolygonOnSurface(const TopoDS_Edge& E, Handle(Poly_Polygon2D)& C, Handle(Geom_Surface)& S, TopLoc_Location& L, const Standard_Integer Index);

  //! 获取边上的三角剖分多边形
  Standard_EXPORT static const Handle(Poly_PolygonOnTriangulation)& PolygonOnTriangulation(const TopoDS_Edge& E, const Handle(Poly_Triangulation)& T, const TopLoc_Location& L);

  //! 获取边上的三角剖分多边形信息
  Standard_EXPORT static void PolygonOnTriangulation(const TopoDS_Edge& E, Handle(Poly_PolygonOnTriangulation)& P, Handle(Poly_Triangulation)& T, TopLoc_Location& L);

  //! 获取边上指定索引的三角剖分多边形信息
  Standard_EXPORT static void PolygonOnTriangulation(const TopoDS_Edge& E, Handle(Poly_PolygonOnTriangulation)& P, Handle(Poly_Triangulation)& T, TopLoc_Location& L, const Standard_Integer Index);

  //! 判断边在曲面上是否闭合（存在两条参数曲线）
  Standard_EXPORT static Standard_Boolean IsClosed(const TopoDS_Edge& E, const TopoDS_Face& F);

  //! 判断边在曲面上是否闭合（存在两条参数曲线）
  Standard_EXPORT static Standard_Boolean IsClosed(const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L);

  //! 判断边在三角剖分中是否闭合（存在两个索引数组）
  Standard_EXPORT static Standard_Boolean IsClosed(const TopoDS_Edge& E, const Handle(Poly_Triangulation)& T, const TopLoc_Location& L);

  //! 获取边的公差
  Standard_EXPORT static Standard_Real Tolerance(const TopoDS_Edge& E);

  //! 获取边的SameParameter标志
  Standard_EXPORT static Standard_Boolean SameParameter(const TopoDS_Edge& E);

  //! 获取边的SameRange标志
  Standard_EXPORT static Standard_Boolean SameRange(const TopoDS_Edge& E);

  //! 判断边是否退化
  Standard_EXPORT static Standard_Boolean Degenerated(const TopoDS_Edge& E);

  //! 获取3D曲线的参数范围
  Standard_EXPORT static void Range(const TopoDS_Edge& E, Standard_Real& First, Standard_Real& Last);

  //! 获取曲面上参数曲线的参数范围
  Standard_EXPORT static void Range(const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L, Standard_Real& First, Standard_Real& Last);

  //! 获取面上参数曲线的参数范围
  Standard_EXPORT static void Range(const TopoDS_Edge& E, const TopoDS_Face& F, Standard_Real& First, Standard_Real& Last);

  //! 获取边端点在曲面上的UV坐标
  Standard_EXPORT static void UVPoints(const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L, gp_Pnt2d& PFirst, gp_Pnt2d& PLast);

  //! 获取边端点在面上的UV坐标
  Standard_EXPORT static void UVPoints(const TopoDS_Edge& E, const TopoDS_Face& F, gp_Pnt2d& PFirst, gp_Pnt2d& PLast);

  //! 设置边端点在曲面上的UV坐标
  Standard_EXPORT static void SetUVPoints(const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L, const gp_Pnt2d& PFirst, const gp_Pnt2d& PLast);

  //! 设置边端点在面上的UV坐标
  Standard_EXPORT static void SetUVPoints(const TopoDS_Edge& E, const TopoDS_Face& F, const gp_Pnt2d& PFirst, const gp_Pnt2d& PLast);

  //! 判断边是否在两个面之间保持连续性
  Standard_EXPORT static Standard_Boolean HasContinuity(const TopoDS_Edge& E, const TopoDS_Face& F1, const TopoDS_Face& F2);

  //! 获取边在两个面之间的连续性等级
  Standard_EXPORT static GeomAbs_Shape Continuity(const TopoDS_Edge& E, const TopoDS_Face& F1, const TopoDS_Face& F2);

  //! 判断边在两个曲面之间是否保持连续性
  Standard_EXPORT static Standard_Boolean HasContinuity(const TopoDS_Edge& E, const Handle(Geom_Surface)& S1, const Handle(Geom_Surface)& S2, const TopLoc_Location& L1, const TopLoc_Location& L2);

  //! 获取边在两个曲面之间的连续性等级
  Standard_EXPORT static GeomAbs_Shape Continuity(const TopoDS_Edge& E, const Handle(Geom_Surface)& S1, const Handle(Geom_Surface)& S2, const TopLoc_Location& L1, const TopLoc_Location& L2);

  //! 判断边是否与任何曲面保持连续性
  Standard_EXPORT static Standard_Boolean HasContinuity(const TopoDS_Edge& E);

  //! 获取边的最大连续性等级（无连续性时返回C0）
  Standard_EXPORT static GeomAbs_Shape MaxContinuity(const TopoDS_Edge& theEdge);

  //! 获取顶点的3D坐标
  Standard_EXPORT static gp_Pnt Pnt(const TopoDS_Vertex& V);

  //! 获取顶点的公差
  Standard_EXPORT static Standard_Real Tolerance(const TopoDS_Vertex& V);

  //! 查找顶点在边上的参数
  //! @return TRUE 查找成功
  Standard_EXPORT static Standard_Boolean Parameter(const TopoDS_Vertex& theV,
    const TopoDS_Edge& theE,
    Standard_Real& theParam);

  //! 获取顶点在边上的参数（无参数时抛出异常）
  Standard_EXPORT static Standard_Real Parameter(const TopoDS_Vertex& V, const TopoDS_Edge& E);

  //! 获取顶点在面上参数曲线的参数
  Standard_EXPORT static Standard_Real Parameter(const TopoDS_Vertex& V, const TopoDS_Edge& E, const TopoDS_Face& F);

  //! 获取顶点在曲面上参数曲线的参数
  Standard_EXPORT static Standard_Real Parameter(const TopoDS_Vertex& V, const TopoDS_Edge& E, const Handle(Geom_Surface)& S, const TopLoc_Location& L);

  //! 获取顶点在面上的UV参数坐标
  Standard_EXPORT static gp_Pnt2d Parameters(const TopoDS_Vertex& V, const TopoDS_Face& F);

  //! 获取形状子元素的最大公差
  //! @param theSubShape 子元素类型（仅支持面/边/顶点）
  Standard_EXPORT static Standard_Real MaxTolerance(const TopoDS_Shape& theShape, const TopAbs_ShapeEnum theSubShape);
};

#endif // _BRep_Tool_HeaderFile