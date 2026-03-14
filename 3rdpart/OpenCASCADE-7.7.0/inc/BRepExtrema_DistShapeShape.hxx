#ifndef _BRepExtrema_DistShapeShape_HeaderFile
#define _BRepExtrema_DistShapeShape_HeaderFile

#include <Bnd_Array1OfBox.hxx>
#include <BRepExtrema_SeqOfSolution.hxx>
#include <BRepExtrema_SolutionElem.hxx>
#include <BRepExtrema_SupportType.hxx>
#include <Extrema_ExtAlgo.hxx>
#include <Extrema_ExtFlag.hxx>
#include <Message_ProgressRange.hxx>
#include <TopoDS_Shape.hxx>
#include <Standard_OStream.hxx>
#include <Standard_DefineAlloc.hxx>
#include <TopTools_IndexedMapOfShape.hxx>

//! 该类提供了计算两个形状（组合体、复合实体、实体、壳、面、线框、边、顶点）之间最小距离的工具。
class BRepExtrema_DistShapeShape {
public:

  DEFINE_STANDARD_ALLOC

    //! 创建一个空工具
    Standard_EXPORT BRepExtrema_DistShapeShape();

  //! 创建工具并计算最小距离（距离值和点对），使用单线程模式下的默认偏差。<br>
  //! 默认偏差值为 Precision::Confusion()。<br>
  //! @param Shape1 - 用于距离计算的第一个形状
  //! @param Shape2 - 用于距离计算的第二个形状
  //! @param F 和 @param A 在计算中未使用，已过时。
  //! @param theRange - 算法的进度指示器
  Standard_EXPORT BRepExtrema_DistShapeShape(const TopoDS_Shape& Shape1,
    const TopoDS_Shape& Shape2,
    const Extrema_ExtFlag F = Extrema_ExtFlag_MINMAX,
    const Extrema_ExtAlgo A = Extrema_ExtAlgo_Grad,
    const Message_ProgressRange& theRange = Message_ProgressRange());
  //! 创建工具并在单线程模式下计算最小距离（距离值和点对）。<br>
  //! 默认偏差值为 Precision::Confusion()。<br>
  //! @param Shape1 - 用于距离计算的第一个形状
  //! @param Shape2 - 用于距离计算的第二个形状
  //! @param theDeflection - 距离计算的精度
  //! @param F 和 @param A 在计算中未使用，已过时。
  //! @param theRange - 算法的进度指示器
  Standard_EXPORT BRepExtrema_DistShapeShape(const TopoDS_Shape& Shape1,
    const TopoDS_Shape& Shape2,
    const Standard_Real theDeflection,
    const Extrema_ExtFlag F = Extrema_ExtFlag_MINMAX,
    const Extrema_ExtAlgo A = Extrema_ExtAlgo_Grad,
    const Message_ProgressRange& theRange = Message_ProgressRange());

  //! 设置最小距离计算的偏差 <br>
  void SetDeflection(const Standard_Real theDeflection) {
    myEps = theDeflection;
  }

  //! 将第一个形状加载到极值计算中 <br>
  Standard_EXPORT void LoadS1(const TopoDS_Shape& Shape1);

  //! 将第二个形状加载到极值计算中 <br>
  Standard_EXPORT void LoadS2(const TopoDS_Shape& Shape1);

  //! 计算最小距离（距离值和点对）。参数 theDeflection 用于指定极值距离相对于最小距离的最大偏差。<br>
  //! 返回计算是否完成的状态。<br>
  //! theRange - 算法的进度指示器
  Standard_EXPORT Standard_Boolean Perform(const Message_ProgressRange& theRange = Message_ProgressRange());

  //! 如果找到最小距离，返回 true。<br>
  Standard_Boolean IsDone() const {
    return myIsDone;
  }

  //! 返回满足最小距离的解的数量。<br>
  Standard_Integer NbSolution() const {
    return mySolutionsShape1.Length();
  }

  //! 返回最小距离的值。<br>
  Standard_EXPORT Standard_Real Value() const;

  //! 如果其中一个形状是实体，而另一个形状完全或部分位于该实体内，则返回 true。<br>
  Standard_Boolean InnerSolution() const {
    return myInnerSol;
  }

  //! 返回第一个形状上第 <N> 个解对应的点 <br>
  const gp_Pnt& PointOnShape1(const Standard_Integer N) const {
    return mySolutionsShape1.Value(N).Point();
  }

  //! 返回第二个形状上第 <N> 个解对应的点 <br>
  const gp_Pnt& PointOnShape2(const Standard_Integer N) const {
    return mySolutionsShape2.Value(N).Point();
  }

  //! 给出第一个形状上第 N 个解所在支撑的类型：<br>
  //!   IsVertex => 第一个形状上的第 N 个解是一个顶点 <br>
  //!   IsOnEdge => 第一个形状上的第 N 个解在一条边上 <br>
  //!   IsInFace => 第一个形状上的第 N 个解在一个面内 <br>
  //! 相应的支撑可以通过 SupportOnShape1 方法获得 <br>
  BRepExtrema_SupportType SupportTypeShape1(const Standard_Integer N) const {
    return mySolutionsShape1.Value(N).SupportKind();
  }

  //! 给出第二个形状上第 N 个解所在支撑的类型：<br>
  //!   IsVertex => 第二个形状上的第 N 个解是一个顶点 <br>
  //!   IsOnEdge => 第二个形状上的第 N 个解在一条边上 <br>
  //!   IsInFace => 第二个形状上的第 N 个解在一个面内 <br>
  //! 相应的支撑可以通过 SupportOnShape2 方法获得 <br>
  BRepExtrema_SupportType SupportTypeShape2(const Standard_Integer N) const {
    return mySolutionsShape2.Value(N).SupportKind();
  }

  //! 给出第一个形状上第 N 个解所在的支撑。<br>
  //! 这个支撑可以是一个顶点、一条边或一个面。<br>
  Standard_EXPORT TopoDS_Shape SupportOnShape1(const Standard_Integer N) const;

  //! 给出第二个形状上第 N 个解所在的支撑。<br>
  //! 这个支撑可以是一个顶点、一条边或一个面。<br>
  Standard_EXPORT TopoDS_Shape SupportOnShape2(const Standard_Integer N) const;

  //! 如果第 N 个解位于第一个形状的一条边上，给出相应的参数 t <br>
  Standard_EXPORT void ParOnEdgeS1(const Standard_Integer N, Standard_Real& t) const;

  //! 如果第 N 个解位于第一个形状的一条边上，给出相应的参数 t <br>
  Standard_EXPORT void ParOnEdgeS2(const Standard_Integer N, Standard_Real& t) const;

  //! 如果第 N 个解位于第一个形状的一个面上，给出相应的参数 (U, V) <br>
  Standard_EXPORT void ParOnFaceS1(const Standard_Integer N, Standard_Real& u, Standard_Real& v) const;

  //! 如果第 N 个解位于第二个形状的一个面上，给出相应的参数 (U, V) <br>
  Standard_EXPORT void ParOnFaceS2(const Standard_Integer N, Standard_Real& u, Standard_Real& v) const;

  //! 在流 o 上打印对象的当前状态信息。<br>
  Standard_EXPORT void Dump(Standard_OStream& o) const;

  //! 设置未使用的参数
  //! 已过时
  void SetFlag(const Extrema_ExtFlag F) {
    myFlag = F;
  }

  //! 设置未使用的参数
  //! 已过时
  void SetAlgo(const Extrema_ExtAlgo A) {
    myAlgo = A;
  }

  //! 如果 isMultiThread == Standard_True，则计算将并行执行。
  void SetMultiThread(Standard_Boolean theIsMultiThread) {
    myIsMultiThread = theIsMultiThread;
  }

  //! 如果计算将并行执行，返回 Standard_True
  //! 默认值为 Standard_False
  Standard_Boolean IsMultiThread() const {
    return myIsMultiThread;
  }

private:

  //! 计算两个形状映射（面、边、顶点）之间的最小距离 <br>
  Standard_Boolean DistanceMapMap(const TopTools_IndexedMapOfShape& Map1,
    const TopTools_IndexedMapOfShape& Map2,
    const Bnd_Array1OfBox& LBox1,
    const Bnd_Array1OfBox& LBox2,
    const Message_ProgressRange& theRange);

  //! 计算两个顶点映射之间的最小距离 <br>
  Standard_Boolean DistanceVertVert(const TopTools_IndexedMapOfShape& theMap1,
    const TopTools_IndexedMapOfShape& theMap2,
    const Message_ProgressRange& theRange);

  Standard_Boolean SolidTreatment(const TopoDS_Shape& theShape,
    const TopTools_IndexedMapOfShape& theMap,
    const Message_ProgressRange& theRange);

private:

  Standard_Real myDistRef;
  Standard_Boolean myIsDone;
  BRepExtrema_SeqOfSolution mySolutionsShape1;
  BRepExtrema_SeqOfSolution mySolutionsShape2;
  Standard_Boolean myInnerSol;
  Standard_Real myEps;
  TopoDS_Shape myShape1;
  TopoDS_Shape myShape2;
  TopTools_IndexedMapOfShape myMapV1;
  TopTools_IndexedMapOfShape myMapV2;
  TopTools_IndexedMapOfShape myMapE1;
  TopTools_IndexedMapOfShape myMapE2;
  TopTools_IndexedMapOfShape myMapF1;
  TopTools_IndexedMapOfShape myMapF2;
  Standard_Boolean myIsInitS1;
  Standard_Boolean myIsInitS2;
  Extrema_ExtFlag myFlag;
  Extrema_ExtAlgo myAlgo;
  Bnd_Array1OfBox myBV1;
  Bnd_Array1OfBox myBV2;
  Bnd_Array1OfBox myBE1;
  Bnd_Array1OfBox myBE2;
  Bnd_Array1OfBox myBF1;
  Bnd_Array1OfBox myBF2;
  Standard_Boolean myIsMultiThread;
};

#endif