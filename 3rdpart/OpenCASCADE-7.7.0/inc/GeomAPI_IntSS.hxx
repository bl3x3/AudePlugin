#ifndef _GeomAPI_IntSS_HeaderFile
#define _GeomAPI_IntSS_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <GeomInt_IntSS.hxx>
#include <Standard_Integer.hxx>
class StdFail_NotDone;
class Standard_OutOfRange;
class Geom_Surface;
class Geom_Curve;

//! 此类实现了用于计算两个曲面之间交线的方法。
//! 结果为Geom库中的曲线。除非曲面是Geom库中的矩形修剪曲面（RectangularTrimmedSurface），
//! 否则曲面使用的"域"为自然参数域。
class GeomAPI_IntSS {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造一个空对象。需通过Perform函数使用两个曲面进一步初始化算法。
    GeomAPI_IntSS();

  //! 计算两个曲面S1和S2之间的交线。参数Tol定义曲线计算的精度，
  //! 大多数情况推荐使用1.0e-7。
  //! 警告：使用IsDone函数验证交线是否成功计算。
  GeomAPI_IntSS(const Handle(Geom_Surface)& S1, const Handle(Geom_Surface)& S2, const Standard_Real Tol);

  //! 用给定参数初始化算法，并计算两个曲面S1和S2之间的交线。
  //! 参数Tol定义曲线计算的精度，大多数情况推荐使用1.0e-7。
  //! 警告：使用IsDone函数验证交线是否成功计算。
  void Perform(const Handle(Geom_Surface)& S1, const Handle(Geom_Surface)& S2, const Standard_Real Tol);

  //! 如果交线计算成功，返回True。
  Standard_Boolean IsDone() const;

  //! 返回计算得到的交线数量。
  //! 异常：如果计算失败，抛出StdFail_NotDone。
  Standard_Integer NbLines() const;

  //! 返回索引为Index的计算交线。
  //! 异常：
  //! - 计算失败时抛出StdFail_NotDone；
  //! - 当Index超出范围[1, NbLines]（NbLines为计算得到的交线数量）时抛出Standard_OutOfRange。
  const Handle(Geom_Curve)& Line(const Standard_Integer Index) const;

protected:

private:

  GeomInt_IntSS myIntersec; // 内部交线计算对象
};

#include <GeomAPI_IntSS.lxx>

#endif // _GeomAPI_IntSS_HeaderFile