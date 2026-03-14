#ifndef _BRepProj_Projection_HeaderFile
#define _BRepProj_Projection_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <TopoDS_Shape.hxx>
#include <TopoDS_Compound.hxx>
#include <TopTools_HSequenceOfShape.hxx>
#include <Standard_Integer.hxx>
#include <TopoDS_Wire.hxx>
class gp_Dir;
class gp_Pnt;

//! 类 BRepProj_Projection 提供了将 TopoDS 中的边（Edge）或线框（Wire）
//! 以圆锥投影和圆柱投影的方式投影到一个形状（Shape）上的功能。
//! 结果将会是一个 TopoDS 中的边或线框。
class BRepProj_Projection {
public:

  // 定义标准内存分配
  DEFINE_STANDARD_ALLOC

    //! 对形状（Shape）上的线框（Wire）进行圆柱投影
    // 标准导出函数
    Standard_EXPORT BRepProj_Projection(const TopoDS_Shape& Wire, const TopoDS_Shape& Shape, const gp_Dir& D);

  //! 对形状（Shape）上的线框（Wire）进行圆锥投影
  // 标准导出函数
  Standard_EXPORT BRepProj_Projection(const TopoDS_Shape& Wire, const TopoDS_Shape& Shape, const gp_Pnt& P);

  //! 如果截面操作失败则返回 false
  Standard_Boolean IsDone() const;

  //! 重置结果线框的迭代器。
  void Init();

  //! 如果存在当前的结果线框则返回 true
  Standard_Boolean More() const;

  //! 移动到下一个结果线框。
  void Next();

  //! 返回当前的结果线框。
  TopoDS_Wire Current() const;

  //! 返回完整的结果，即作为线框组合的复合形状。
  TopoDS_Compound Shape() const;

protected:

private:

  //! 用工具（Tool）对形状（Shape）进行截面操作
  //! 并将结果存储在相关字段中。
  // 标准导出函数
  Standard_EXPORT void BuildSection(const TopoDS_Shape& Shape, const TopoDS_Shape& Tool);

  Standard_Boolean myIsDone;  // 操作是否完成的标志
  TopoDS_Shape myLsh;  // 某个形状对象
  TopoDS_Compound myShape;  // 复合形状对象
  Handle(TopTools_HSequenceOfShape) mySection;  // 形状序列的句柄
  Standard_Integer myItr;  // 迭代器索引
};

#include <BRepProj_Projection.lxx>

#endif // _BRepProj_Projection_HeaderFile