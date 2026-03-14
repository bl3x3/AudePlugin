#ifndef _BRepOffsetAPI_MakeFilling_HeaderFile
#define _BRepOffsetAPI_MakeFilling_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <BRepFill_Filling.hxx>
#include <BRepBuilderAPI_MakeShape.hxx>
#include <Standard_Boolean.hxx>
#include <Standard_Real.hxx>
#include <GeomAbs_Shape.hxx>
#include <TopTools_ListOfShape.hxx>
class TopoDS_Face;
class TopoDS_Edge;
class gp_Pnt;
class TopoDS_Shape;

//! N边填充
//! 该算法用于从以下元素构建面：
//! * 一组边，这些边定义了面的边界以及面的支撑曲面必须满足的一些约束
//! * 一组边和点，这些边和点定义了支撑曲面必须满足的一些约束
//! * 一个初始曲面，通过变形该曲面以满足约束
//! * 一组用于控制约束的参数
//!
//! 面的支撑曲面通过变形初始曲面计算得到，以满足给定的约束。
//! 边界边集定义了面的轮廓线。
//!
//! 如果未提供初始曲面，算法会自动计算初始曲面。
//! 如果边集不连通（自由约束），算法会自动计算缺失的边。
//!
//! 限制：
//! * 如果某些约束不兼容，算法将不考虑这些约束。
//!   因此，在包含不兼容约束的区域，约束可能无法满足。
//! * 定义面边界的约束必须按顺序输入，以形成连续的轮廓线。
//!
//! 其他应用：
//! * 变形面以满足内部约束
//! * 变形面以提高与相邻面的G1连续性
class BRepOffsetAPI_MakeFilling : public BRepBuilderAPI_MakeShape {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造一个轮廓填充对象，由以下参数定义：
    //! - 能量最小化准则的次数 Degree
    //! - 曲线上的点数 NbPtsOnCur
    //! - 迭代次数 NbIter
    //! - 布尔值 Anisotropie（各向异性）
    //! - 2D公差 Tol2d
    //! - 3D公差 Tol3d
    //! - 角度公差 TolAng
    //! - 曲率公差 TolCur
    //! - 最高多项式次数 MaxDeg
    //! - 最大段数 MaxSeg
    //! 如果布尔值Anisotropie为true，当U方向长度与V方向长度的比值显示两者差异很大时，
    //! 例如，当曲面非常长时，算法的性能会更好。
    Standard_EXPORT BRepOffsetAPI_MakeFilling(const Standard_Integer Degree = 3, const Standard_Integer NbPtsOnCur = 15, const Standard_Integer NbIter = 2, const Standard_Boolean Anisotropie = Standard_False, const Standard_Real Tol2d = 0.00001, const Standard_Real Tol3d = 0.0001, const Standard_Real TolAng = 0.01, const Standard_Real TolCurv = 0.1, const Standard_Integer MaxDeg = 8, const Standard_Integer MaxSegments = 9);

  //! 设置用于控制约束的公差值：
  //! Tol2d: 2D公差
  //! Tol3d: 3D公差，即支撑曲面与约束之间允许的最大距离
  //! TolAng: 角度公差，即曲面法向与约束之间允许的最大角度
  //! TolCurv: 曲率公差，即曲面与约束之间允许的最大曲率差异
  Standard_EXPORT void SetConstrParam(const Standard_Real Tol2d = 0.00001, const Standard_Real Tol3d = 0.0001, const Standard_Real TolAng = 0.01, const Standard_Real TolCurv = 0.1);

  //! 设置用于求解的参数。
  //! 这些参数的默认值已被选择为具有良好的质量/性能比。
  //! Degree: 用于计算曲面变形的能量最小化准则的阶数
  //!         默认值为3
  //!         推荐值为i+2，其中i是约束的最大阶数
  //! NbPtsOnCur: 边离散化的平均点数
  //! NbIter: 过程的最大迭代次数
  //!         每次迭代时，离散化点数会增加
  //! Anisotropie: 各向异性
  Standard_EXPORT void SetResolParam(const Standard_Integer Degree = 3, const Standard_Integer NbPtsOnCur = 15, const Standard_Integer NbIter = 2, const Standard_Boolean Anisotropie = Standard_False);

  //! 设置用于逼近填充曲面的参数，包括：
  //! - MaxDeg - 定义填充曲面的多项式的最高次数
  //! - MaxSegments - 填充曲面可以具有的最大段数
  Standard_EXPORT void SetApproxParam(const Standard_Integer MaxDeg = 8, const Standard_Integer MaxSegments = 9);

  //! 加载初始曲面Surf以开始曲面构造。
  //! 如果算法构造的曲面可能很复杂，这个可选函数会很有用。
  //! 正在构造的面的支撑曲面通过变形Surf计算得到，以满足给定的约束。
  //! 边界边集定义了面的轮廓线。
  //! 如果未提供初始曲面，算法会自动计算。如果边集不连通（自由约束），
  //! 会自动计算缺失的边。
  //! 重要提示：初始曲面必须具有正交的局部坐标，即
  //! 在曲面的每个点上，偏导数dS/du和dS/dv必须正交。
  //! 如果此条件不满足，可能会导致结果曲面失真。
  Standard_EXPORT void LoadInitSurface(const TopoDS_Face& Surf);

  //! 添加一个新约束，该约束也定义了面轮廓线的一条边
  //! Order: 约束的阶数：
  //! GeomAbs_C0：曲面必须通过边的3D表示
  //! GeomAbs_G1：曲面必须通过边的3D表示，并且与边的第一个面保持相切
  //! GeomAbs_G2：曲面必须通过边的3D表示，并且与边的第一个面保持相切和曲率连续
  //! 如果边在面上没有表示，且阶数为GeomAbs_G1或GeomAbs_G2，会引发ConstructionError异常。
  Standard_EXPORT Standard_Integer Add(const TopoDS_Edge& Constr, const GeomAbs_Shape Order, const Standard_Boolean IsBound = Standard_True);

  //! 添加一个新约束，该约束也定义了面轮廓线的一条边
  //! Order: 约束的阶数：
  //! GeomAbs_C0：曲面必须通过边的3D表示
  //! GeomAbs_G1：曲面必须通过边的3D表示，并且与给定的面保持相切
  //! GeomAbs_G2：曲面必须通过边的3D表示，并且与给定的面保持相切和曲率连续
  //! 如果边在给定面上没有2D表示，会引发ConstructionError异常。
  Standard_EXPORT Standard_Integer Add(const TopoDS_Edge& Constr, const TopoDS_Face& Support, const GeomAbs_Shape Order, const Standard_Boolean IsBound = Standard_True);

  //! 在面上添加自由约束。相应的边必须自动重新计算。它始终是边界。
  Standard_EXPORT Standard_Integer Add(const TopoDS_Face& Support, const GeomAbs_Shape Order);

  //! 添加点约束。
  Standard_EXPORT Standard_Integer Add(const gp_Pnt& Point);

  //! 添加点约束。
  Standard_EXPORT Standard_Integer Add(const Standard_Real U, const Standard_Real V, const TopoDS_Face& Support, const GeomAbs_Shape Order);

  //! 构建结果面
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 测试填充面的计算是否已完成。
  Standard_EXPORT virtual Standard_Boolean IsDone() const Standard_OVERRIDE;

  //! 返回从形状<S>生成的形状列表。
  Standard_EXPORT virtual const TopTools_ListOfShape& Generated(const TopoDS_Shape& S) Standard_OVERRIDE;

  //! 返回结果与约束之间的最大距离。这在构造时设置。
  Standard_EXPORT Standard_Real G0Error() const;

  //! 返回结果与约束之间的最大角度。这在构造时设置。
  Standard_EXPORT Standard_Real G1Error() const;

  //! 返回结果与约束之间的最大角度。这在构造时设置。
  Standard_EXPORT Standard_Real G2Error() const;

  //! 返回结果与索引为Index的约束之间达到的最大距离。这在构造时设置。
  Standard_EXPORT Standard_Real G0Error(const Standard_Integer Index);

  //! 返回结果与约束之间的最大角度。这在构造时设置。
  Standard_EXPORT Standard_Real G1Error(const Standard_Integer Index);

  //! 返回在结果与索引为Index的约束之间发现的最大曲率差异。
  Standard_EXPORT Standard_Real G2Error(const Standard_Integer Index);

protected:

private:

  BRepFill_Filling myFilling;
};

#endif // _BRepOffsetAPI_MakeFilling_HeaderFile