#ifndef _ProjLib_ProjectOnSurface_HeaderFile
#define _ProjLib_ProjectOnSurface_HeaderFile

#include <Adaptor3d_Surface.hxx>

class Geom_BSplineCurve;

//! 将一条曲线投影到一个曲面上。投影结果（一条三维曲线）将是一个近似值。
class ProjLib_ProjectOnSurface {
public:

  // 定义标准内存分配
  DEFINE_STANDARD_ALLOC

    //! 创建一个空的投影器。
    // 标准导出函数
    Standard_EXPORT ProjLib_ProjectOnSurface();

  //! 创建一个垂直于曲面 <S> 的投影器。
  // 标准导出函数
  Standard_EXPORT ProjLib_ProjectOnSurface(const Handle(Adaptor3d_Surface)& S);

  // 标准导出函数
  Standard_EXPORT virtual ~ProjLib_ProjectOnSurface();

  //! 将曲面设置为 <S>。
  //! 若要计算投影，你必须加载曲线。
  // 标准导出函数
  Standard_EXPORT void Load(const Handle(Adaptor3d_Surface)& S);

  //! 计算曲线 <C> 在曲面上的投影。
  // 标准导出函数
  Standard_EXPORT void Load(const Handle(Adaptor3d_Curve)& C, const Standard_Real Tolerance);

  //! 判断投影操作是否完成。
  Standard_Boolean IsDone() const { return myIsDone; }

  //! 获取投影结果的 B 样条曲线。
  // 标准导出函数
  Standard_EXPORT Handle(Geom_BSplineCurve) BSpline() const;

private:

  // 待投影的曲线
  Handle(Adaptor3d_Curve) myCurve;
  // 投影到的曲面
  Handle(Adaptor3d_Surface) mySurface;
  // 投影计算时使用的公差
  Standard_Real myTolerance;
  // 表示投影操作是否完成的标志
  Standard_Boolean myIsDone;
  // 投影结果的 B 样条曲线
  Handle(Geom_BSplineCurve) myResult;
};

#endif // _ProjLib_ProjectOnSurface_HeaderFile