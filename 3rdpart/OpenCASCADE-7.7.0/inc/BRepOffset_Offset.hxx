#ifndef _BRepOffset_Offset_HeaderFile
#define _BRepOffset_Offset_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <BRepOffset_Status.hxx>
#include <TopoDS_Face.hxx>
#include <TopTools_DataMapOfShapeShape.hxx>
#include <GeomAbs_JoinType.hxx>
#include <GeomAbs_Shape.hxx>
#include <TopTools_ListOfShape.hxx>
class TopoDS_Edge;
class TopoDS_Vertex;

// 解决与X11头文件的命名冲突
#ifdef Status
#undef Status
#endif

//! 此类用于计算基本的偏移曲面。
//! 评估生成的偏移：
//! 1 - 从一个面生成。
//! 2 - 从一条边生成。
//! 3 - 从一个顶点生成。
class BRepOffset_Offset {
public:

  DEFINE_STANDARD_ALLOC

    Standard_EXPORT BRepOffset_Offset();

  Standard_EXPORT BRepOffset_Offset(const TopoDS_Face& Face, const Standard_Real Offset, const Standard_Boolean OffsetOutside = Standard_True, const GeomAbs_JoinType JoinType = GeomAbs_Arc);

  //! 当你想共享从另一个面生成的边时调用此方法。
  //! 例如：当两个面相切时，公共边只会生成一条边（没有管道）。
  //!
  //! 映射将按如下方式填充：
  //!
  //! Created(E) = E'
  //! 其中：E = <Face>的一条边
  //! E' = 在共享E的另一个面的偏移中E的图像，且连续性至少为G1
  Standard_EXPORT BRepOffset_Offset(const TopoDS_Face& Face, const Standard_Real Offset, const TopTools_DataMapOfShapeShape& Created, const Standard_Boolean OffsetOutside = Standard_True, const GeomAbs_JoinType JoinType = GeomAbs_Arc);

  Standard_EXPORT BRepOffset_Offset(const TopoDS_Edge& Path, const TopoDS_Edge& Edge1, const TopoDS_Edge& Edge2, const Standard_Real Offset, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  Standard_EXPORT BRepOffset_Offset(const TopoDS_Edge& Path, const TopoDS_Edge& Edge1, const TopoDS_Edge& Edge2, const Standard_Real Offset, const TopoDS_Edge& FirstEdge, const TopoDS_Edge& LastEdge, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  //! 只有当Polynomial为True时才使用Tol和Conti
  //! (用于执行近似计算)
  Standard_EXPORT BRepOffset_Offset(const TopoDS_Vertex& Vertex, const TopTools_ListOfShape& LEdge, const Standard_Real Offset, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  Standard_EXPORT void Init(const TopoDS_Face& Face, const Standard_Real Offset, const Standard_Boolean OffsetOutside = Standard_True, const GeomAbs_JoinType JoinType = GeomAbs_Arc);

  Standard_EXPORT void Init(const TopoDS_Face& Face, const Standard_Real Offset, const TopTools_DataMapOfShapeShape& Created, const Standard_Boolean OffsetOutside = Standard_True, const GeomAbs_JoinType JoinType = GeomAbs_Arc);

  Standard_EXPORT void Init(const TopoDS_Edge& Path, const TopoDS_Edge& Edge1, const TopoDS_Edge& Edge2, const Standard_Real Offset, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  Standard_EXPORT void Init(const TopoDS_Edge& Path, const TopoDS_Edge& Edge1, const TopoDS_Edge& Edge2, const Standard_Real Offset, const TopoDS_Edge& FirstEdge, const TopoDS_Edge& LastEdge, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  //! 只有当Polynomial为True时才使用Tol和Conti
  //! (用于执行近似计算)
  Standard_EXPORT void Init(const TopoDS_Vertex& Vertex, const TopTools_ListOfShape& LEdge, const Standard_Real Offset, const Standard_Boolean Polynomial = Standard_False, const Standard_Real Tol = 1.0e-4, const GeomAbs_Shape Conti = GeomAbs_C1);

  //! 仅用于滚动球算法。自由边界上的管道
  Standard_EXPORT void Init(const TopoDS_Edge& Edge, const Standard_Real Offset);

  const TopoDS_Shape& InitialShape() const;

  Standard_EXPORT const TopoDS_Face& Face() const;

  Standard_EXPORT TopoDS_Shape Generated(const TopoDS_Shape& Shape) const;

  Standard_EXPORT BRepOffset_Status Status() const;

protected:

private:

  TopoDS_Shape myShape;
  BRepOffset_Status myStatus;
  TopoDS_Face myFace;
  TopTools_DataMapOfShapeShape myMap;
};

#include <BRepOffset_Offset.lxx>

#endif // _BRepOffset_Offset_HeaderFile