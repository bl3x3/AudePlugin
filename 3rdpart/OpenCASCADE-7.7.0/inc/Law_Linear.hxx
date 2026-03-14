#ifndef _Law_Linear_HeaderFile
#define _Law_Linear_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <Law_Function.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_Integer.hxx>
#include <TColStd_Array1OfReal.hxx>

class Law_Linear;
DEFINE_STANDARD_HANDLE(Law_Linear, Law_Function)

//! 描述一个线性演化规律。
class Law_Linear : public Law_Function {
public:

  //! 构造一个空的线性演化规律。
  Standard_EXPORT Law_Linear();

  //! 通过同时指定以下两项来定义此线性演化规律：
  //! - 参数的边界 Pdeb 和 Pfin，以及
  //! - 函数在这两个参数边界处的值 Valdeb 和 Valfin。
  Standard_EXPORT void Set(const Standard_Real Pdeb, const Standard_Real Valdeb,
    const Standard_Real Pfin, const Standard_Real Valfin);

  //! 返回 GeomAbs_CN
  Standard_EXPORT GeomAbs_Shape Continuity() const Standard_OVERRIDE;

  //! 返回 1
  Standard_EXPORT Standard_Integer NbIntervals(const GeomAbs_Shape S) const Standard_OVERRIDE;

  Standard_EXPORT void Intervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 返回此函数在参数为 X 的点处的值。
  Standard_EXPORT Standard_Real Value(const Standard_Real X) Standard_OVERRIDE;

  //! 返回此函数在参数为 X 的点处的值 F 以及一阶导数 D。
  Standard_EXPORT void D1(const Standard_Real X, Standard_Real& F, Standard_Real& D) Standard_OVERRIDE;

  //! 返回此函数在参数为 X 的点处的值、一阶导数和二阶导数。
  Standard_EXPORT void D2(const Standard_Real X, Standard_Real& F, Standard_Real& D, Standard_Real& D2) Standard_OVERRIDE;

  //! 返回一个与 <me> 在参数 <First> 和 <Last> 之间等效的规律。<Tol> 用于测试三维点的混淆情况。
  //! 如果该规律不是 Cn 类的，那么在确定 <First> 和 <Last> 处的导数时，此函数很有用。
  Standard_EXPORT Handle(Law_Function) Trim(const Standard_Real PFirst, const Standard_Real PLast, const Standard_Real Tol) const Standard_OVERRIDE;

  //! 返回该函数的参数边界。
  Standard_EXPORT void Bounds(Standard_Real& PFirst, Standard_Real& PLast) Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(Law_Linear, Law_Function)

protected:

private:

  Standard_Real valdeb;  // 起始值
  Standard_Real valfin;  // 结束值
  Standard_Real pdeb;    // 起始参数
  Standard_Real pfin;    // 结束参数
};

#endif // _Law_Linear_HeaderFile