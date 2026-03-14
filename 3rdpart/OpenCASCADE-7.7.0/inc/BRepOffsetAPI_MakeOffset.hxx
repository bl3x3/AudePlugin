#ifndef _BRepOffsetAPI_MakeOffset_HeaderFile
#define _BRepOffsetAPI_MakeOffset_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>

#include <TopoDS_Face.hxx>
#include <TopTools_ListOfShape.hxx>
#include <BRepFill_ListOfOffsetWire.hxx>
#include <BRepBuilderAPI_MakeShape.hxx>
class TopoDS_Wire;
class TopoDS_Shape;

//! 描述了从平面中一组导线生成偏移导线的算法
//! MakeOffset对象提供了以下功能框架：
//! - 定义偏移构造
//! - 实现构造算法
//! - 查询结果
class BRepOffsetAPI_MakeOffset : public BRepBuilderAPI_MakeShape {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造一个用于创建空偏移的算法
    Standard_EXPORT BRepOffsetAPI_MakeOffset();

  //! 构造一个用于创建与脊柱曲线Spine平行的算法
  Standard_EXPORT BRepOffsetAPI_MakeOffset(const TopoDS_Face& Spine, const GeomAbs_JoinType Join = GeomAbs_Arc, const Standard_Boolean IsOpenResult = Standard_False);

  //! 初始化算法以构造与脊柱曲线Spine平行的线
  //! Join定义了脊柱曲线中凸顶点生成的平行线类型
  //! 默认类型是GeomAbs_Arc，其中顶点生成圆弧段
  //! 如果连接类型是GeomAbs_Intersection，在凸顶点相交的边会生成延长至相交的边
  Standard_EXPORT void Init(const TopoDS_Face& Spine, const GeomAbs_JoinType Join = GeomAbs_Arc, const Standard_Boolean IsOpenResult = Standard_False);

  Standard_EXPORT BRepOffsetAPI_MakeOffset(const TopoDS_Wire& Spine, const GeomAbs_JoinType Join = GeomAbs_Arc, const Standard_Boolean IsOpenResult = Standard_False);

  //! 初始化偏移计算
  Standard_EXPORT void Init(const GeomAbs_JoinType Join = GeomAbs_Arc, const Standard_Boolean IsOpenResult = Standard_False);

  //! 设置近似标志
  //! 用于将输入轮廓转换为由2D圆弧和2D线段组成的轮廓
  Standard_EXPORT void SetApprox(const Standard_Boolean ToApprox);

  //! 初始化算法以构造与导线Spine平行的线
  Standard_EXPORT void AddWire(const TopoDS_Wire& Spine);

  //! 计算与脊柱曲线相距Offset距离的平行线
  //! 并在脊柱平面的法向量方向上距离为Alt的高度处
  //! 异常：如果偏移未构建完成，抛出StdFail_NotDone
  Standard_EXPORT void Perform(const Standard_Real Offset, const Standard_Real Alt = 0.0);

  //! 构建结果形状（从MakeShape重定义）
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 返回从形状<S>创建的形状列表
  Standard_EXPORT virtual const TopTools_ListOfShape& Generated(const TopoDS_Shape& S) Standard_OVERRIDE;

  //! 将面中的每个导线转换为由圆弧和线段组成的轮廓
  //! 同时也构建新的3D曲线
  Standard_EXPORT static TopoDS_Face ConvertFace(const TopoDS_Face& theFace,
    const Standard_Real theAngleTolerance);

protected:

private:

  Standard_Boolean myIsInitialized;
  Standard_Boolean myLastIsLeft;
  GeomAbs_JoinType myJoin;
  Standard_Boolean myIsOpenResult;
  Standard_Boolean myIsToApprox;
  TopoDS_Face myFace;
  TopTools_ListOfShape myWires;
  BRepFill_ListOfOffsetWire myLeft;
  BRepFill_ListOfOffsetWire myRight;
};

#endif // _BRepOffsetAPI_MakeOffset_HeaderFile