#ifndef _BRepAlgoAPI_Section_HeaderFile
#define _BRepAlgoAPI_Section_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Boolean.hxx>
#include <BRepAlgoAPI_BooleanOperation.hxx>
class BOPAlgo_PaveFiller;
class TopoDS_Shape;
class gp_Pln;
class Geom_Surface;

//! 该算法用于在参数体和工具体之间执行求交操作。
//! 求交操作的结果由顶点和边组成。
//! 求交操作的结果包含：
//! 1. 新的顶点，这些顶点是点/点、边/边、边/面、面/面相交的结果
//! 2. 顶点，这些顶点是点/边、点/面相交的结果
//! 3. 新的边，这些边是面/面相交的结果
//! 4. 作为公共块的边
class BRepAlgoAPI_Section : public BRepAlgoAPI_BooleanOperation {
public:

  DEFINE_STANDARD_ALLOC

    //! 空构造函数
    Standard_EXPORT BRepAlgoAPI_Section();
  Standard_EXPORT virtual ~BRepAlgoAPI_Section();

  //! 空构造函数
  //! <PF> - 执行的PaveFiller对象
  Standard_EXPORT BRepAlgoAPI_Section(const BOPAlgo_PaveFiller& PF);

  //! 带有两个形状的构造函数
  //! <S1>  - 参数体
  //! <S2>  - 工具体
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const TopoDS_Shape& S1, const TopoDS_Shape& S2,
    const Standard_Boolean PerformNow = Standard_True);

  //! 带有两个形状的构造函数
  //! <S1>  - 参数体
  //! <S2>  - 工具体
  //! <PF> - 执行的PaveFiller对象
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const TopoDS_Shape& S1, const TopoDS_Shape& S2,
    const BOPAlgo_PaveFiller& aDSF, const Standard_Boolean PerformNow = Standard_True);

  //! 带有两个形状的构造函数
  //! <S1>  - 参数体
  //! <Pl>  - 工具体（平面）
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const TopoDS_Shape& S1, const gp_Pln& Pl, const Standard_Boolean PerformNow = Standard_True);

  //! 带有两个形状的构造函数
  //! <S1>  - 参数体
  //! <Sf>  - 工具体（曲面）
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const TopoDS_Shape& S1, const Handle(Geom_Surface)& Sf, const Standard_Boolean PerformNow = Standard_True);

  //! 带有两个形状的构造函数
  //! <Sf>  - 参数体（曲面）
  //! <S2>  - 工具体
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const Handle(Geom_Surface)& Sf, const TopoDS_Shape& S2, const Standard_Boolean PerformNow = Standard_True);

  //! 带有两个形状的构造函数
  //! <Sf1>  - 参数体（曲面）
  //! <Sf2>  - 工具体（曲面）
  //! <PerformNow> - 标志：
  //! 如果 <PerformNow> 为True - 算法立即执行
  //! 已弃用
  Standard_EXPORT BRepAlgoAPI_Section(const Handle(Geom_Surface)& Sf1, const Handle(Geom_Surface)& Sf2, const Standard_Boolean PerformNow = Standard_True);

  //! 初始化参数体
  //! <S1>  - 参数体
  //! 已弃用
  Standard_EXPORT void Init1(const TopoDS_Shape& S1);

  //! 初始化参数体
  //! <Pl>  - 参数体（平面）
  //! 已弃用
  Standard_EXPORT void Init1(const gp_Pln& Pl);

  //! 初始化参数体
  //! <Sf>  - 参数体（曲面）
  //! 已弃用
  Standard_EXPORT void Init1(const Handle(Geom_Surface)& Sf);

  //! 初始化工具体
  //! <S2>  - 工具体
  //! 已弃用
  Standard_EXPORT void Init2(const TopoDS_Shape& S2);

  //! 初始化工具体
  //! <Pl>  - 工具体（平面）
  //! 已弃用
  Standard_EXPORT void Init2(const gp_Pln& Pl);

  //! 初始化工具体
  //! <Sf>  - 工具体（曲面）
  //! 已弃用
  Standard_EXPORT void Init2(const Handle(Geom_Surface)& Sf);

  Standard_EXPORT void Approximation(const Standard_Boolean B);

  //! 指示是否应该（或不应该）在参数体上计算P曲线。
  //! 默认情况下，结果的边没有定义参数二维曲线（p曲线）。
  //! 如果 ComputePCurve1 为true，则会进行进一步的计算，
  //! 以将参数体参数空间中的P曲线附加到构造的边上。
  //! 已弃用
  Standard_EXPORT void ComputePCurveOn1(const Standard_Boolean B);

  //! 指示是否应该（或不应该）在工具体上计算P曲线。
  //! 默认情况下，结果的边没有定义参数二维曲线（p曲线）。
  //! 如果 ComputePCurve1 为true，则会进行进一步的计算，
  //! 以将工具体参数空间中的P曲线附加到构造的边上。
  //! 已弃用
  Standard_EXPORT void ComputePCurveOn2(const Standard_Boolean B);

  //! 执行算法
  //! 填充干涉数据结构（如果有必要）
  //! 构建操作的结果。
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 获取产生求交边 <E> 的第一个部分的面。
  //! 在以下3个条件下返回True：
  //! 1/ <E> 是 Shape() 方法返回的边。
  //! 2/ 求交操作的第一个部分是一个形状。
  //! 3/ <E> 是在相交曲线上构建的（即 <E>
  //! 不是公共边的结果）
  //! 当返回False时，F 保持不变。
  //! 已弃用
  Standard_EXPORT Standard_Boolean HasAncestorFaceOn1(const TopoDS_Shape& E, TopoDS_Shape& F) const;

  //! 识别上一次计算得到的相交边 E 的原始面，
  //! 即边 E 所在的两个原始形状的面：
  //! -      HasAncestorFaceOn1 给出第一个形状中的原始面，
  //! -      HasAncestorFaceOn2 给出第二个形状中的原始面。
  //! 如果找到原始面 F，则这些函数返回 true；否则返回 false。
  //! 对于边 E，如果满足以下条件，则可以识别其原始面：
  //! - 该算法上一次计算的第一个部分是一个形状，
  //! 即它在算法构造时或之后通过 Init1 函数设置时，
  //! 不是作为曲面或平面给出的，
  //! - E 是该求交算法上一次计算构建的基本边之一。
  //! 要正确使用这些函数，必须在使用原始面之前测试返回的布尔值：
  //! 只有当返回的布尔值为 true 时，F 才是有意义的。
  //! 已弃用
  Standard_EXPORT Standard_Boolean HasAncestorFaceOn2(const TopoDS_Shape& E, TopoDS_Shape& F) const;

protected:

  Standard_EXPORT void Init(const Standard_Boolean PerformNow);

  Standard_EXPORT virtual void SetAttributes() Standard_OVERRIDE;

private:

  Standard_Boolean myApprox;
  Standard_Boolean myComputePCurve1;
  Standard_Boolean myComputePCurve2;
};

#endif // _BRepAlgoAPI_Section_HeaderFile