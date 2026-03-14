#ifndef _BRepAlgoAPI_Cut_HeaderFile
#define _BRepAlgoAPI_Cut_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>

#include <BRepAlgoAPI_BooleanOperation.hxx>
class BOPAlgo_PaveFiller;
class TopoDS_Shape;

//! 类 Cut 提供参数体与工具体之间的布尔差运算
//! （布尔减法操作）。
class BRepAlgoAPI_Cut : public BRepAlgoAPI_BooleanOperation {
public:

  DEFINE_STANDARD_ALLOC

    //! 空构造函数
    Standard_EXPORT BRepAlgoAPI_Cut();
  Standard_EXPORT virtual ~BRepAlgoAPI_Cut();

  //! 空构造函数
  //! <PF> - 已执行的 PaveFiller 对象
  Standard_EXPORT BRepAlgoAPI_Cut(const BOPAlgo_PaveFiller& PF);

  //! 带两个形状的构造函数
  //! <S1> - 参数体
  //! <S2> - 工具体
  //! <anOperation> - 操作类型
  //! 已过时
  Standard_EXPORT BRepAlgoAPI_Cut(const TopoDS_Shape& S1, const TopoDS_Shape& S2,
    const Message_ProgressRange& theRange = Message_ProgressRange());

  //! 带两个形状的构造函数
  //! <S1> - 参数体
  //! <S2> - 工具体
  //! <anOperation> - 操作类型
  //! <PF> - 已执行的 PaveFiller 对象
  //! <bFWD> - 是否使用前向算法
  //! 已过时
  Standard_EXPORT BRepAlgoAPI_Cut(const TopoDS_Shape& S1, const TopoDS_Shape& S2, const BOPAlgo_PaveFiller& aDSF,
    const Standard_Boolean bFWD = Standard_True,
    const Message_ProgressRange& theRange = Message_ProgressRange());

protected:

private:
};

#endif // _BRepAlgoAPI_Cut_HeaderFile