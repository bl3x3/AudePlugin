#ifndef _BRepBuilderAPI_MakeFace_HeaderFile
#define _BRepBuilderAPI_MakeFace_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <BRepLib_MakeFace.hxx>
#include <BRepBuilderAPI_MakeShape.hxx>
#include <Standard_Real.hxx>
#include <BRepBuilderAPI_FaceError.hxx>
class TopoDS_Face;
class gp_Pln;
class gp_Cylinder;
class gp_Cone;
class gp_Sphere;
class gp_Torus;
class Geom_Surface;
class TopoDS_Wire;

//! 提供构建面的方法。
//!
//! 可以通过以下方式构建一个面：
//!
//! * 从一个曲面构建。
//!
//! - 来自几何处理包（gp）的基本曲面。
//!
//! - 来自几何模块（Geom）的曲面。
//!
//! * 从一个曲面和U、V参数值构建。
//!
//! * 从一条线框构建。
//!
//! - 如果可能的话，自动找到对应的曲面。
//!
//! * 从一个曲面和一条线框构建。
//!
//! - 会给出一个“内部（Inside）”标志，当这个标志为真时，
//! 线框会被定向，以便在曲面上界定出一个有限的区域。
//!
//! * 从一个面和一条线框构建。
//!
//! - 新的线框是一个穿孔。
class BRepBuilderAPI_MakeFace : public BRepBuilderAPI_MakeShape {
public:

  // 定义标准内存分配
  DEFINE_STANDARD_ALLOC

    //! 未实现（构造函数）。
    Standard_EXPORT BRepBuilderAPI_MakeFace();

  //! 加载一个面。对添加线框很有用。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const TopoDS_Face& F);

  //! 从一个平面构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Pln& P);

  //! 从一个圆柱体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cylinder& C);

  //! 从一个圆锥体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cone& C);

  //! 从一个球体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Sphere& S);

  //! 从一个圆环面构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Torus& C);

  //! 从一个曲面构建一个面。接受用于处理退化边的容差值（TolDegen）。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const Handle(Geom_Surface)& S, const Standard_Real TolDegen);

  //! 从一个平面构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Pln& P, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax);

  //! 从一个圆柱体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cylinder& C, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax);

  //! 从一个圆锥体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cone& C, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax);

  //! 从一个球体构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Sphere& S, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax);

  //! 从一个圆环面构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Torus& C, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax);

  //! 从一个曲面构建一个面。接受用于处理退化边的容差值（TolDegen）。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const Handle(Geom_Surface)& S, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax, const Standard_Real TolDegen);

  //! 从线框中找到一个曲面并构建一个面。
  //! 如果<OnlyPlane>为真，计算得到的曲面将是一个平面。
  //! 如果无法找到平面，“未完成（NotDone）”标志将被设置。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const TopoDS_Wire& W, const Standard_Boolean OnlyPlane = Standard_False);

  //! 从一个平面和一条线框构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Pln& P, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 从一个圆柱体和一条线框构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cylinder& C, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 从一个圆锥体和一条线框构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Cone& C, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 从一个球体和一条线框构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Sphere& S, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 从一个圆环面和一条线框构建一个面。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const gp_Torus& C, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 从一个曲面和一条线框构建一个面。
  //! 如果曲面S不是平面，
  //! 它必须包含线框W中所有边的参数曲线（pcurves），
  //! 否则将创建错误的形状。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const Handle(Geom_Surface)& S, const TopoDS_Wire& W, const Standard_Boolean Inside = Standard_True);

  //! 将线框<W>添加到面<F>中
  //! 创建一个面的一般方法是提供
  //! - 一个曲面S作为面的支撑（几何域），
  //! - 以及一条线框W来界定它。
  //! 面的边界也可以通过四个参数值
  //! umin、umax、vmin、vmax来定义，这些参数值确定了
  //! 曲面参数空间中的等参限制。通过这种方式，定义了一个面片。
  //! 参数值是可选的。如果省略了这些参数值，
  //! 将使用曲面的自然边界。会自动
  //! 使用定义的边界构建一条线框。使用这条线框最多会创建
  //! 四条边和四个顶点（当对应的参数值为无穷大时，不会创建边）。
  //! 然后可以使用函数Add添加线框，以定义面的其他
  //! 限制条件。这些限制条件表示孔洞。可以通过这种方式添加
  //! 多个线框，前提是这些线框不相互交叉，并且它们在
  //! 曲面上只定义一个区域。（不过要注意，这一点不会被检查）。
  //! 禁止添加线框的情况
  //! 请注意，在这种模式下，如果线框W的边被声明为面的内部边，
  //! 第三种情况是有效的。结果是，这些边不再是面的边界。
  //! 会给面赋予一个默认容差（Precision::Confusion()），
  //! 在使用各种算法构建面的过程中，这个容差可能会增大。
  //! 应用于参数的规则
  //! 对于曲面：
  //! - 曲面不能为空指针（空句柄）。
  //! - 如果曲面是一个修剪过的曲面，将使用其基础曲面。
  //! - 对于线框：线框由相连的边组成，每条
  //! 边在曲面的参数域中都有一个参数曲线描述；
  //! 换句话说，就是作为一条参数曲线（pcurve）。
  //! 对于参数：
  //! - 参数值必须在曲面（或者如果曲面是修剪过的，
  //! 则是其基础曲面）的参数范围内。如果这个
  //! 条件不满足，将无法构建面，并且Error
  //! 函数将返回BRepBuilderAPI_ParametersOutOfRange。
  //! - 在周期性曲面上，在给定的参数方向上，
  //! 边界参数p1和p2会通过加上或减去
  //! 周期来进行调整，以便使p1在曲面的参数范围内，
  //! 并且使得p2 - p1 <= Period，其中Period是
  //! 曲面在这个参数方向上的周期。
  //! - 参数值可以是无穷大。在对应的方向上
  //! 将不会有边和顶点。
  Standard_EXPORT BRepBuilderAPI_MakeFace(const TopoDS_Face& F, const TopoDS_Wire& W);

  //! 通过创建一个面F的副本（新对象）来初始化（或重新初始化）
  //! 面的构建，以便使用函数Add向其中添加线框。
  //! 注意：只有当你想独立处理两个面的几何形状时，
  //! 才需要进行这种完整的几何形状复制。
  Standard_EXPORT void Init(const TopoDS_Face& F);

  //! 在曲面S上初始化（或重新初始化）面的构建。如果Bound为真，
  //! 将自动从曲面S的自然边界创建一条线框，并将其添加到面中
  //! 以界定该面。如果Bound为假，则不会添加线框。
  //! 当已知实际边界时，会使用这个选项。在这个初始化之后，
  //! 可以使用函数Add将这些边界添加到面中。
  //! TolDegen参数用于在启用自然边界计算时处理退化边。
  Standard_EXPORT void Init(const Handle(Geom_Surface)& S, const Standard_Boolean Bound, const Standard_Real TolDegen);

  //! 在曲面S上初始化（或重新初始化）面的构建，
  //! 在u参数方向上由两个参数值UMin和UMax限制，
  //! 在v参数方向上由两个参数值VMin和VMax限制。
  //! 警告
  //! 错误返回：
  //! - 当给定的参数超出曲面或修剪曲面的基础曲面的边界时，
  //! 返回BRepBuilderAPI_ParametersOutOfRange。
  //! TolDegen参数用于处理退化边。
  Standard_EXPORT void Init(const Handle(Geom_Surface)& S, const Standard_Real UMin, const Standard_Real UMax, const Standard_Real VMin, const Standard_Real VMax, const Standard_Real TolDegen);

  //! 将线框W作为一个孔洞添加到已构建的面中。
  //! 警告
  //! W不能与面的其他边界交叉，并且所有
  //! 边界必须在曲面上只定义一个区域。
  //! （不过要注意，这一点不会被检查）。
  //! 示例
  //! // 一个圆柱体
  //! gp_Cylinder C = ..;
  //! // 一条线框
  //! TopoDS_Wire W = ...;
  //! BRepBuilderAPI_MakeFace MF(C);
  //! MF.Add(W);
  //! TopoDS_Face F = MF;
  Standard_EXPORT void Add(const TopoDS_Wire& W);

  //! 如果这个算法得到了一个有效的面，则返回真。
  Standard_EXPORT virtual Standard_Boolean IsDone() const Standard_OVERRIDE;

  //! 返回构建状态
  //! 如果面构建完成，返回BRepBuilderAPI_FaceDone，或者
  //! - 返回BRepBuilderAPI_FaceError枚举的其他值，
  //! 指示构建失败的原因，特别是当给定的参数超出
  //! 曲面边界时。
  Standard_EXPORT BRepBuilderAPI_FaceError Error() const;

  //! 返回构建好的面。
  //! 异常情况
  //! 如果没有构建面，则抛出StdFail_NotDone异常。
  Standard_EXPORT const TopoDS_Face& Face() const;
  Standard_EXPORT operator TopoDS_Face() const;

protected:

private:

  BRepLib_MakeFace myMakeFace;
};

#endif // _BRepBuilderAPI_MakeFace_HeaderFile