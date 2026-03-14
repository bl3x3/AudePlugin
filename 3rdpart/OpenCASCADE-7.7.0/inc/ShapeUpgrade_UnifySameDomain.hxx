#ifndef _ShapeUpgrade_UnifySameDomain_HeaderFile
#define _ShapeUpgrade_UnifySameDomain_HeaderFile

#include <BRepTools_History.hxx>
#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <TopoDS_Shape.hxx>
#include <Standard_Boolean.hxx>
#include <Standard_Transient.hxx>
#include <TopTools_DataMapOfShapeShape.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_MapOfShape.hxx>
#include <TopTools_SequenceOfShape.hxx>
#include <Geom_Plane.hxx>
#include <Precision.hxx>
class ShapeBuild_ReShape;


class ShapeUpgrade_UnifySameDomain;
DEFINE_STANDARD_HANDLE(ShapeUpgrade_UnifySameDomain, Standard_Transient)

//! 该工具尝试统一位于相同几何位置的形状的面和边。
//! 如果一组相邻的面/边位于重合的曲面/曲线上，则面/边被视为"同域"。
//! 在这种情况下，这些面/边可以统一为一个面/边。
//! ShapeUpgrade_UnifySameDomain 通过一个形状和以下可选参数进行初始化：
//! UnifyFaces - 尝试统一所有可能的面
//! UnifyEdges - 尝试统一所有可能的边
//! ConcatBSplines - 如果此标志设置为true，则所有位于具有C1连续性的B样条或贝塞尔曲线上的相邻边
//! 将在其公共顶点处合并为一条公共边。
//!
//! 输入形状可以是包含面或边的任何类型 - 组合体、实体、壳、线框、任何类型形状的组合。
//! 算法保留组合体、实体、壳和线框的结构。例如，如果两个壳有一条公共边，并且共享这条边的面
//! 位于同一表面上，算法不会统一这些面，否则壳的结构将被破坏。
//! 然而，如果这些面属于不同的面组合，则它们将被统一。
//! 
//! 该工具的输出结果是统一后的形状。
//!
//! 在统一过程中记录初始形状的所有修改。
//! History方法用于：<br>
//! - 设置初始形状子形状修改历史的占位符；<br>
//! - 获取收集的历史记录。<br>
//! 算法默认提供历史记录的占位符并收集历史记录。
//! 要避免收集历史记录，应将占位符设置为空句柄。
class ShapeUpgrade_UnifySameDomain : public Standard_Transient {

public:

  typedef NCollection_DataMap<TopoDS_Shape, Handle(Geom_Plane), TopTools_ShapeMapHasher> DataMapOfFacePlane;

  //! 空构造函数
  Standard_EXPORT ShapeUpgrade_UnifySameDomain();

  //! 构造函数，定义输入形状和必要的标志。
  //! 它不执行统一操作。
  Standard_EXPORT ShapeUpgrade_UnifySameDomain
  (const TopoDS_Shape& aShape,
    const Standard_Boolean UnifyEdges = Standard_True,
    const Standard_Boolean UnifyFaces = Standard_True,
    const Standard_Boolean ConcatBSplines = Standard_False);

  //! 使用形状和必要的标志进行初始化。
  //! 它不执行统一操作。
  //! 如果您打算将History占位符设为null，请在初始化后执行。
  Standard_EXPORT void Initialize
  (const TopoDS_Shape& aShape,
    const Standard_Boolean UnifyEdges = Standard_True,
    const Standard_Boolean UnifyFaces = Standard_True,
    const Standard_Boolean ConcatBSplines = Standard_False);

  //! 设置标志，定义在非流形拓扑情况下是否允许在合并面内创建内部边。
  //! 如果没有此标志，则禁止通过多连接边进行合并。默认值为false。
  Standard_EXPORT void AllowInternalEdges(const Standard_Boolean theValue);

  //! 设置形状，避免合并其面/边。
  //! 此形状可以是顶点或边。
  //! 如果形状是顶点，则禁止合并连接的边。
  //! 如果形状是边，则禁止合并连接的面。
  //! 此方法可以调用多次以保留多个形状。
  Standard_EXPORT void KeepShape(const TopoDS_Shape& theShape);

  //! 设置形状映射，避免合并其面/边。
  //! 它允许传递一个已准备好使用的映射，而不是多次调用KeepShape方法。
  Standard_EXPORT void KeepShapes(const TopTools_MapOfShape& theShapes);

  //! 设置标志，定义算法在修改输入形状时的行为。
  //! 如果此标志等于True，则在修改过程中不能修改输入（原始）形状。默认值为true。
  Standard_EXPORT void SetSafeInputMode(Standard_Boolean theValue);

  //! 设置线性公差。在决定是否合并形状时，它起到弦误差的作用。默认值为Precision::Confusion()。
  void SetLinearTolerance(const Standard_Real theValue) {
    myLinTol = theValue;
  }

  //! 设置角度公差。如果两个形状形成的连接角度大于此值，则它们不会被合并。默认值为Precision::Angular()。
  void SetAngularTolerance(const Standard_Real theValue) {
    myAngTol = (theValue < Precision::Angular() ? Precision::Angular() : theValue);
  }

  //! 执行统一并构建结果形状。
  Standard_EXPORT void Build();

  //! 返回结果形状
  const TopoDS_Shape& Shape() const {
    return myShape;
  }

  //! 返回处理过的形状的历史记录。
  const Handle(BRepTools_History)& History() const {
    return myHistory;
  }

  //! 返回处理过的形状的历史记录。
  Handle(BRepTools_History)& History() {
    return myHistory;
  }

  DEFINE_STANDARD_RTTIEXT(ShapeUpgrade_UnifySameDomain, Standard_Transient)

protected:

  struct SubSequenceOfEdges;

protected:

  //! 如果可能，此方法从位于重合曲面上的每组面创建一个公共面
  Standard_EXPORT void UnifyFaces();

  //! 如果可能，此方法从每组平滑连接的边创建一个公共边，这些边是同一对面的公共边
  Standard_EXPORT void UnifyEdges();

  void IntUnifyFaces(const TopoDS_Shape& theInpShape,
    TopTools_IndexedDataMapOfShapeListOfShape& theGMapEdgeFaces,
    const TopTools_MapOfShape& theFreeBoundMap);

  //! 将边序列拆分为链序列
  Standard_Boolean MergeEdges(TopTools_SequenceOfShape& SeqEdges,
    const TopTools_IndexedDataMapOfShapeListOfShape& theVFmap,
    NCollection_Sequence<SubSequenceOfEdges>& SeqOfSubSeqOfEdges,
    const TopTools_MapOfShape& NonMergVrt);

  //! 尝试统一位于相同几何位置的边序列和另一组边
  Standard_Boolean MergeSeq(TopTools_SequenceOfShape& SeqEdges,
    const TopTools_IndexedDataMapOfShapeListOfShape& theVFmap,
    const TopTools_MapOfShape& nonMergVert);

  //! 如果可能，将边序列合并为一条边
  Standard_Boolean MergeSubSeq(const TopTools_SequenceOfShape& theChain,
    const TopTools_IndexedDataMapOfShapeListOfShape& theVFmap,
    TopoDS_Edge& OutEdge);

  //! 将链的参数曲线统一为边的一条参数曲线
  void UnionPCurves(const TopTools_SequenceOfShape& theChain,
    TopoDS_Edge& theEdge);

  //! 填充操作期间的修改历史记录。
  Standard_EXPORT void FillHistory();

private:

  //! 从边序列生成边的子序列。
  //! 每个子序列中的边可以合并为一条边。
  static void generateSubSeq(const TopTools_SequenceOfShape& anInpEdgeSeq,
    NCollection_Sequence<SubSequenceOfEdges>& SeqOfSubSeqOfEdges,
    Standard_Boolean IsClosed, double theAngTol, double theLinTol,
    const TopTools_MapOfShape& AvoidEdgeVrt,
    const TopTools_IndexedDataMapOfShapeListOfShape& theVFmap);

private:

  TopoDS_Shape myInitShape;
  Standard_Real myLinTol;
  Standard_Real myAngTol;
  Standard_Boolean myUnifyFaces;
  Standard_Boolean myUnifyEdges;
  Standard_Boolean myConcatBSplines;
  Standard_Boolean myAllowInternal;
  Standard_Boolean mySafeInputMode;
  TopoDS_Shape myShape;
  Handle(ShapeBuild_ReShape) myContext;
  TopTools_MapOfShape myKeepShapes;
  DataMapOfFacePlane myFacePlaneMap;
  TopTools_IndexedDataMapOfShapeListOfShape myEFmap;
  TopTools_DataMapOfShapeShape myFaceNewFace;

  Handle(BRepTools_History) myHistory; //!< 历史记录。
};

#endif // _ShapeUpgrade_UnifySameDomain_HeaderFile