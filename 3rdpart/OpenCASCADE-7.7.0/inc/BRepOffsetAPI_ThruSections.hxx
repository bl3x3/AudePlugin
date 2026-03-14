#ifndef _BRepOffsetAPI_ThruSections_HeaderFile
#define _BRepOffsetAPI_ThruSections_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <TopTools_SequenceOfShape.hxx>
#include <TopoDS_Face.hxx>
#include <TopTools_DataMapOfShapeShape.hxx>
#include <TopTools_DataMapOfShapeListOfInteger.hxx>
#include <TopTools_DataMapOfShapeInteger.hxx>
#include <GeomAbs_Shape.hxx>
#include <Approx_ParametrizationType.hxx>
#include <Standard_Integer.hxx>
#include <BRepBuilderAPI_MakeShape.hxx>
#include <TopTools_Array1OfShape.hxx>
#include <NCollection_Handle.hxx>

class TopoDS_Wire;
class TopoDS_Vertex;
class TopoDS_Shape;
class Geom_BSplineSurface;
class BRepFill_Generator;

//! 描述了构建放样体的函数。这是一个通过一组按给定顺序排列的截面的壳或实体。
//! 通常，截面是线框，但第一个和最后一个截面可以是顶点（点截面）。
class BRepOffsetAPI_ThruSections : public BRepBuilderAPI_MakeShape {
public:

  DEFINE_STANDARD_ALLOC

    //! 初始化一个算法，用于构建一个通过一组截面的壳或实体，其中：
    //! -          isSolid为true时，构建算法将构建一个实体；为false时（默认值），构建一个壳。
    //! -          ruled为true时，在两个连续线框的边之间生成的面是直纹面；为false时（默认值），这些面通过近似算法进行平滑处理。
    //! -          pres3d定义了近似算法使用的精度标准；默认值为1.0e - 6。
    //! 使用AddWire和AddVertex来定义要构建的壳或实体的连续截面。
    Standard_EXPORT BRepOffsetAPI_ThruSections(const Standard_Boolean isSolid = Standard_False, const Standard_Boolean ruled = Standard_False, const Standard_Real pres3d = 1E-6);

  //! 初始化此算法，用于构建一个通过一组截面的壳或实体，其中：
  //! - isSolid为true时，此构建算法将构建一个实体；为false时，构建一个壳。默认值为false。
  //! - ruled为true时，在两个连续线框的边之间生成的面是直纹面；为false时（默认值），这些面通过近似算法进行平滑处理。
  //! - pres3d定义了近似算法使用的精度标准；默认值为1.0e - 6。
  //! 使用AddWire和AddVertex来定义要构建的壳或实体的连续截面。
  Standard_EXPORT void Init(const Standard_Boolean isSolid = Standard_False, const Standard_Boolean ruled = Standard_False, const Standard_Real pres3d = 1E-6);

  //! 将线框wire添加到构建壳或实体所通过的截面集合中。
  //! 使用Build函数来构建形状。
  Standard_EXPORT void AddWire(const TopoDS_Wire& wire);

  //! 将顶点Vertex（点截面）添加到构建壳或实体所通过的截面集合中。顶点只能作为第一个或最后一个截面添加到截面集合中。至少需要通过AddWire方法将一个线框添加到截面集合中。
  //! 使用Build函数来构建形状。
  Standard_EXPORT void AddVertex(const TopoDS_Vertex& aVertex);

  //! 设置/取消设置计算线框的原点和方向的选项，以避免产生扭曲的结果，并更新线框使其具有相同数量的边。
  Standard_EXPORT void CheckCompatibility(const Standard_Boolean check = Standard_True);

  //! 定义近似算法
  Standard_EXPORT void SetSmoothing(const Standard_Boolean UseSmoothing);

  //! 定义近似过程中使用的参数化类型
  Standard_EXPORT void SetParType(const Approx_ParametrizationType ParType);

  //! 定义近似过程中使用的连续性
  Standard_EXPORT void SetContinuity(const GeomAbs_Shape C);

  //! 定义优化过程中使用的准则的权重。
  //!
  //! 如果Wi <= 0
  Standard_EXPORT void SetCriteriumWeight(const Standard_Real W1, const Standard_Real W2, const Standard_Real W3);

  //! 定义结果曲面的最大U阶数
  Standard_EXPORT void SetMaxDegree(const Standard_Integer MaxDeg);

  //! 返回近似过程中使用的参数化类型
  Standard_EXPORT Approx_ParametrizationType ParType() const;

  //! 返回近似过程中使用的连续性
  Standard_EXPORT GeomAbs_Shape Continuity() const;

  //! 返回结果曲面的最大U阶数
  Standard_EXPORT Standard_Integer MaxDegree() const;

  //! 定义近似算法
  Standard_EXPORT Standard_Boolean UseSmoothing() const;

  //! 返回优化过程中使用的准则的权重。
  Standard_EXPORT void CriteriumWeight(Standard_Real& W1, Standard_Real& W2, Standard_Real& W3) const;

  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 如果是实体，返回放样体底部的TopoDS形状
  Standard_EXPORT const TopoDS_Shape& FirstShape() const;

  //! 如果是实体，返回放样体顶部的TopoDS形状
  Standard_EXPORT const TopoDS_Shape& LastShape() const;

  //! 如果是直纹面
  //! 返回除最后一个线框外，每条边生成的面
  //! 如果是平滑面
  //! 返回第一个线框的每条边生成的面
  Standard_EXPORT TopoDS_Shape GeneratedFace(const TopoDS_Shape& Edge) const;

  //! 设置可变输入状态。
  //! 如果为true，则输入轮廓可以在放样操作内部进行修改。默认值为true。
  Standard_EXPORT void SetMutableInput(const Standard_Boolean theIsMutableInput);

  //! 返回由壳生成算法从形状S生成的新形状列表。
  //! 此函数是从BRepBuilderAPI_MakeShape::Generated重新定义的。
  //! S可以是给定轮廓（参见AddWire和AddVertex方法）的边或顶点。
  Standard_EXPORT virtual const TopTools_ListOfShape& Generated(const TopoDS_Shape& S) Standard_OVERRIDE;

  //! 返回原始线框列表
  const TopTools_ListOfShape& Wires() const {
    return myInputWires;
  }
  //! 返回当前的可变输入状态
  Standard_EXPORT Standard_Boolean IsMutableInput() const;

protected:

private:

  Standard_EXPORT void CreateRuled();

  Standard_EXPORT void CreateSmoothed();

  Standard_EXPORT Handle(Geom_BSplineSurface) TotalSurf(const TopTools_Array1OfShape& shapes,
    const Standard_Integer NbSect,
    const Standard_Integer NbEdges,
    const Standard_Boolean w1Point,
    const Standard_Boolean w2Point,
    const Standard_Boolean vClosed) const;

  TopTools_ListOfShape myInputWires; //!< 输入线框列表
  TopTools_SequenceOfShape myWires;  //!< 工作线框
  TopTools_DataMapOfShapeListOfInteger myEdgeNewIndices;
  TopTools_DataMapOfShapeInteger myVertexIndex;
  Standard_Integer myNbEdgesInSection;
  Standard_Boolean myIsSolid;
  Standard_Boolean myIsRuled;
  Standard_Boolean myWCheck;
  Standard_Real myPres3d;
  TopoDS_Face myFirst;
  TopoDS_Face myLast;
  Standard_Boolean myDegen1;
  Standard_Boolean myDegen2;
  TopTools_DataMapOfShapeShape myEdgeFace;
  GeomAbs_Shape myContinuity;
  Approx_ParametrizationType myParamType;
  Standard_Integer myDegMax;
  Standard_Real myCritWeights[3];
  Standard_Boolean myUseSmoothing;
  Standard_Boolean myMutableInput;
  NCollection_Handle<BRepFill_Generator> myBFGenerator;
};

#endif // _BRepOffsetAPI_ThruSections_HeaderFile