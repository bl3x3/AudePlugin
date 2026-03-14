#ifndef _BRepPrimAPI_MakeRevol_HeaderFile
#define _BRepPrimAPI_MakeRevol_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <BRepSweep_Revol.hxx>
#include <TopTools_ListOfShape.hxx>
#include <BRepPrimAPI_MakeSweep.hxx>
#include <BRepTools_History.hxx>
class TopoDS_Shape;
class gp_Ax1;

//! 用于创建旋转扫掠拓扑的类。
//!
//! 旋转扫掠由以下元素定义：
//!
//! * 一个作为扫掠基础的拓扑。
//!
//! 基础拓扑不能包含实体（也不能包含组合实体）。
//!
//! 基础拓扑可以在结果中被复制或共享。
//!
//! * 一个旋转轴和旋转角度：
//!
//! - 轴是 gp 库中的 Ax1 对象。
//!
//! - 角度范围在 [0, 2*Pi] 之间。
//!
//! - 角度的默认值为 2*Pi。
//!
//! 结果是一个维度更高的拓扑：
//!
//! - 顶点 -> 边。
//! - 边 -> 面。
//! - 线框 -> 壳。
//! - 面 -> 实体。
//! - 壳 -> 组合实体。
//!
//! 对组合体进行扫掠时，会对组合体中的元素分别进行扫掠，
//! 并创建一个包含这些结果的组合体。
class BRepPrimAPI_MakeRevol : public BRepPrimAPI_MakeSweep {
public:

  DEFINE_STANDARD_ALLOC

    //! 构建以 S 为基础形状、A 为旋转轴、D 为旋转角度的旋转体。
    //! 如果 C 为 true，则复制 S。
    Standard_EXPORT BRepPrimAPI_MakeRevol(const TopoDS_Shape& S, const gp_Ax1& A, const Standard_Real D, const Standard_Boolean Copy = Standard_False);

  //! 构建以 S 为基础形状、A 为旋转轴、旋转角度为 2*Pi 的旋转体。
  //! 如果 C 为 true，则复制 S。
  Standard_EXPORT BRepPrimAPI_MakeRevol(const TopoDS_Shape& S, const gp_Ax1& A, const Standard_Boolean Copy = Standard_False);

  //! 返回内部的扫掠算法对象。
  Standard_EXPORT const BRepSweep_Revol& Revol() const;

  //! 构建最终的形状（重写自 MakeShape）。
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 返回旋转体的起始形状（与生成形状重合）。
  Standard_EXPORT TopoDS_Shape FirstShape() Standard_OVERRIDE;

  //! 返回旋转体的结束形状。
  Standard_EXPORT TopoDS_Shape LastShape() Standard_OVERRIDE;

  //! 返回从形状 S 生成的形状列表
  //! 警告：形状 S 必须是顶点、边、面、实体类型的形状。
  //! 对于其他类型的形状，该方法始终返回空列表
  Standard_EXPORT virtual const TopTools_ListOfShape& Generated(const TopoDS_Shape& S) Standard_OVERRIDE;

  //! 如果形状 S 已被删除，则返回 true。
  Standard_EXPORT virtual Standard_Boolean IsDeleted(const TopoDS_Shape& S) Standard_OVERRIDE;

  //! 返回由 theShape（生成形状的子形状）生成的旋转起始处的 TopoDS 形状。
  Standard_EXPORT TopoDS_Shape FirstShape(const TopoDS_Shape& theShape);

  //! 返回由 theShape（生成形状的子形状）生成的旋转结束处的 TopoDS 形状。
  Standard_EXPORT TopoDS_Shape LastShape(const TopoDS_Shape& theShape);

  //! 检查结果中是否存在退化边。
  Standard_EXPORT Standard_Boolean HasDegenerated() const;

  //! 返回退化边的列表
  Standard_EXPORT const TopTools_ListOfShape& Degenerated() const;

protected:

  //! 检查生成自相交曲面的可能性
  //! 如果所有曲面都有效，则返回 true
  Standard_EXPORT Standard_Boolean CheckValidity(const TopoDS_Shape& theShape, const gp_Ax1& theA);

private:

  BRepSweep_Revol myRevol;
  TopTools_ListOfShape myDegenerated;
  Handle(BRepTools_History) myHist;
  Standard_Boolean myIsBuild;
};

#endif // _BRepPrimAPI_MakeRevol_HeaderFile