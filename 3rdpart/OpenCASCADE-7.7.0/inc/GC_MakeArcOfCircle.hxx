#ifndef _GC_MakeArcOfCircle_HeaderFile
#define _GC_MakeArcOfCircle_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <GC_Root.hxx>
#include <Geom_TrimmedCurve.hxx>

class gp_Circ;
class gp_Pnt;
class gp_Vec;


//! 实现3D空间中圆弧的构造算法。构造结果为一个Geom_TrimmedCurve曲线。
//! 一个GC_MakeArcOfCircle对象提供了以下框架：
//! -   定义圆弧的构造方式，
//! -   实现构造算法，
//! -   查看构造结果。特别地，
//! Value函数会返回构造好的圆弧。
class GC_MakeArcOfCircle : public GC_Root {
public:

  DEFINE_STANDARD_ALLOC


    //! 从一个圆上，在两个角度Alpha1和Alpha2（以弧度为单位）之间构造一段圆弧（Geom中的TrimmedCurve）。
    Standard_EXPORT GC_MakeArcOfCircle(const gp_Circ& Circ, const Standard_Real Alpha1, const Standard_Real Alpha2, const Standard_Boolean Sense);

  //! 从一个圆上，在点<P>和角度Alpha（以弧度为单位）之间构造一段圆弧（Geom中的TrimmedCurve）。
  Standard_EXPORT GC_MakeArcOfCircle(const gp_Circ& Circ, const gp_Pnt& P, const Standard_Real Alpha, const Standard_Boolean Sense);

  //! 从一个圆上，在两个点P1和P2之间构造一段圆弧（Geom中的TrimmedCurve）。
  Standard_EXPORT GC_MakeArcOfCircle(const gp_Circ& Circ, const gp_Pnt& P1, const gp_Pnt& P2, const Standard_Boolean Sense);

  //! 由三个点P1、P2、P3构造一段圆弧（Geom中的TrimmedCurve），该圆弧介于点P1和P2之间。
  Standard_EXPORT GC_MakeArcOfCircle(const gp_Pnt& P1, const gp_Pnt& P2, const gp_Pnt& P3);

  //! 由两个点P1、P2以及圆弧在点P1处的切线构造一段圆弧（Geom中的TrimmedCurve）。
  //! 圆弧的方向如下：
  //! -   由点P1、P3、P2的顺序所确定的方向；
  //! -   由向量V所定义的方向；
  //! -   对于其他语法：
  //! -   若Sense为true，则为圆Circ的方向；
  //! -   若Sense为false，则为与圆Circ相反的方向。
  //! 注意：Alpha1、Alpha2和Alpha均为角度值，以弧度为单位。
  //! 警告
  //! 若发生错误（即IsDone返回false时），Status函数会返回：
  //! -   gce_ConfusedPoints（点重合错误），如果：
  //! -   三个点P1、P2、P3中任意两个重合，或者
  //! -   P1和P2重合；或者
  //! -   gce_IntersectionError（相交错误），如果：
  //! -   P1、P2、P3共线且不重合，或者
  //! -   由点P1和P2定义的向量与向量V共线。
  Standard_EXPORT GC_MakeArcOfCircle(const gp_Pnt& P1, const gp_Vec& V, const gp_Pnt& P2);

  //! 返回构造好的圆弧。
  //! 若未构造出圆弧，会抛出StdFail_NotDone异常。
  Standard_EXPORT const Handle(Geom_TrimmedCurve)& Value() const;

  operator const Handle(Geom_TrimmedCurve)& () const { return Value(); }

private:
  Handle(Geom_TrimmedCurve) TheArc;
};

#endif // _GC_MakeArcOfCircle_HeaderFile