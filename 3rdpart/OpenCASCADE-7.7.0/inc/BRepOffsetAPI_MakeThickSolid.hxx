#ifndef _BRepOffsetAPI_MakeThickSolid_HeaderFile
#define _BRepOffsetAPI_MakeThickSolid_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <BRepOffsetAPI_MakeOffsetShape.hxx>
#include <TopTools_ListOfShape.hxx>
#include <BRepOffset_Mode.hxx>
#include <Standard_Boolean.hxx>
#include <GeomAbs_JoinType.hxx>
class TopoDS_Shape;


//! 描述用于构建空心实体的函数。
//! 空心实体由一个初始实体和该实体上的一组要移除的面构建而成。
//! 实体剩余的面构成空心实体的壁，其厚度在构建时定义。
//! 该实体由初始实体 <S> 和 <S> 中的一组面 {Fi} 构建，
//! 构建的实体由两个由 {Fi} 封闭的壳组成。第一个壳 <SS> 由 <S> 中除 {Fi} 外的所有面组成。
//! 第二个壳是 <SS> 的偏移壳。
//! MakeThickSolid 对象提供了一个框架，用于：
//! - 定义空心实体的横截面
//! - 实现构建算法
//! - 查询结果
class BRepOffsetAPI_MakeThickSolid : public BRepOffsetAPI_MakeOffsetShape {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造函数，不执行任何操作。
    Standard_EXPORT BRepOffsetAPI_MakeThickSolid();

  //! 使用简单算法构造实体。
  //! 根据其性质，无法设置封闭面列表。
  //! 此算法不支持移除面。这是因为在创建偏移时不计算相交。
  //! 期望输入非封闭壳或面。
  Standard_EXPORT void MakeThickSolidBySimple(const TopoDS_Shape& theS,
    const Standard_Real theOffsetValue);

  //! 从实体 S 构建空心实体，方法是从 S 中移除封闭面集合 ClosingFaces，其中：
  //! Offset 定义壁的厚度。其符号指示空心形状在实体表面的哪一侧构建；
  //! - Tol 定义生成形状中重合的公差标准；
  //! - Mode 定义应用于形状 S 自由边的平行线构造类型。目前，仅实现了一种构造类型，
  //! 即自由边不生成平行线的类型；这对应于默认值 BRepOffset_Skin；
  //! Intersection 指定算法必须如何工作以限制两个相邻形状的平行线：
  //! - 如果 Intersection 为 false（默认值），则计算与两个相邻形状的平行线的相交，
  //! - 如果 Intersection 为 true，则在考虑所有生成的平行线的情况下计算相交；
  //! 此计算方法更通用，因为它避免了在偏移形状中从形状 S 上的小尺寸特征生成的自相交，
  //! 但是此方法尚未完全实现，因此不建议使用；
  //! - SelfInter 告诉算法是否需要对结果形状应用消除自相交的计算。
  //! 但是，由于此功能尚未实现，因此应使用默认值（false）；
  //! - Join 定义如何填充两个相邻面的平行线之间可能出现的孔。
  //! 它可以取值 GeomAbs_Arc 或 GeomAbs_Intersection：
  //! - 如果 Join 等于 GeomAbs_Arc，则在两个相邻平行线的两个自由边之间生成管道，
  //! 并在顶点的"图像"上生成球体；这是默认值，
  //! - 如果 Join 等于 GeomAbs_Intersection，则将两个相邻面的平行线放大并相交，
  //! 以使面的平行线上没有自由边。
  //! RemoveIntEdges 标志定义是否从结果中移除内部边。
  //! 警告
  //! 由于 MakeThickSolid 的算法基于 MakeOffsetShape 算法，
  //! 因此警告与 MakeOffsetShape 相同。
  Standard_EXPORT void MakeThickSolidByJoin(const TopoDS_Shape& S,
    const TopTools_ListOfShape& ClosingFaces,
    const Standard_Real Offset,
    const Standard_Real Tol,
    const BRepOffset_Mode Mode = BRepOffset_Skin,
    const Standard_Boolean Intersection = Standard_False,
    const Standard_Boolean SelfInter = Standard_False,
    const GeomAbs_JoinType Join = GeomAbs_Arc,
    const Standard_Boolean RemoveIntEdges = Standard_False,
    const Message_ProgressRange& theRange = Message_ProgressRange());

  // 不执行任何操作。
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 返回从形状 <S> 修改而来的形状列表。
  Standard_EXPORT virtual const TopTools_ListOfShape& Modified(const TopoDS_Shape& S) Standard_OVERRIDE;
};

#endif // _BRepOffsetAPI_MakeThickSolid_HeaderFile
