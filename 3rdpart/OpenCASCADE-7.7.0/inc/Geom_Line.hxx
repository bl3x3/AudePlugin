#ifndef _Geom_Line_HeaderFile
#define _Geom_Line_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <gp_Ax1.hxx>
#include <Geom_Curve.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_Integer.hxx>
class gp_Lin;
class gp_Pnt;
class gp_Dir;
class gp_Vec;
class gp_Trsf;
class Geom_Geometry;

class Geom_Line;
// 定义标准句柄 Geom_Line，其基类为 Geom_Curve
DEFINE_STANDARD_HANDLE(Geom_Line, Geom_Curve)

//! 描述一条无限长的直线。
//! 一条直线由一个轴（gp_Ax1 对象）定义并在空间中定位，该轴给出了直线的原点和单位向量。
//! Geom_Line 直线是参数化的：
//! P (U) = O + U*Dir，其中：
//! - P 是参数为 U 的点，
//! - O 是原点，Dir 是其定位轴的单位向量。
//! 参数范围是 ] -∞, +∞ [。
//! 直线的方向由其定位轴的单位向量给出。
class Geom_Line : public Geom_Curve {
public:

  //! 创建一条位于三维空间中，由轴放置 A1 定位的直线。
  //! A1 的位置点是直线的原点。
  Standard_EXPORT Geom_Line(const gp_Ax1& A1);

  //! 根据 gp 包中一个非临时的直线对象创建一条直线。
  Standard_EXPORT Geom_Line(const gp_Lin& L);

  //! 构造一条通过点 P 且与向量 V 平行的直线
  //! （P 和 V 分别是直线定位轴的原点和单位向量）。
  Standard_EXPORT Geom_Line(const gp_Pnt& P, const gp_Dir& V);

  //! 设置 <me>，使其具有与 L 相同的几何属性。
  Standard_EXPORT void SetLin(const gp_Lin& L);

  //! 更改直线的方向。
  Standard_EXPORT void SetDirection(const gp_Dir& V);

  //! 更改直线的“位置”点（原点）。
  Standard_EXPORT void SetLocation(const gp_Pnt& P);

  //! 更改 <me> 的“位置”和“方向”。
  Standard_EXPORT void SetPosition(const gp_Ax1& A1);

  //! 返回一个来自 gp 包的非临时直线，其几何属性与 <me> 相同
  Standard_EXPORT gp_Lin Lin() const;

  //! 返回这条直线的定位轴；这也是它的局部坐标系。
  Standard_EXPORT const gp_Ax1& Position() const;

  //! 更改这条直线的方向。结果是，这条直线定位轴的单位向量被反转。
  Standard_EXPORT void Reverse() Standard_OVERRIDE;

  //! 计算这条直线上参数为 U 的点在反转后的直线上的参数。
  //! 对于一条直线，返回的值是 -U。
  Standard_EXPORT Standard_Real ReversedParameter(const Standard_Real U) const Standard_OVERRIDE;

  //! 返回这条直线的第一个参数值。这个值是 Standard_Real::RealFirst()。
  Standard_EXPORT Standard_Real FirstParameter() const Standard_OVERRIDE;

  //! 返回这条直线的最后一个参数值。这个值是 Standard_Real::RealLast()。
  Standard_EXPORT Standard_Real LastParameter() const Standard_OVERRIDE;

  //! 返回 false
  Standard_EXPORT Standard_Boolean IsClosed() const Standard_OVERRIDE;

  //!返回 false
  Standard_EXPORT Standard_Boolean IsPeriodic() const Standard_OVERRIDE;

  //! 返回 GeomAbs_CN，这是任何直线的全局连续性。
  Standard_EXPORT GeomAbs_Shape Continuity() const Standard_OVERRIDE;

  //! 返回 true。
  //! 如果 N < 0，则抛出异常。
  Standard_EXPORT Standard_Boolean IsCN(const Standard_Integer N) const Standard_OVERRIDE;

  //! 将参数为 U 的点存储在 P 中返回。
  //! P (U) = O + U * Dir，其中 O 是直线的“位置”点，Dir 是直线的方向。
  Standard_EXPORT void D0(const Standard_Real U, gp_Pnt& P) const Standard_OVERRIDE;

  //! 返回参数为 U 的点 P 和一阶导数 V1。
  Standard_EXPORT void D1(const Standard_Real U, gp_Pnt& P, gp_Vec& V1) const Standard_OVERRIDE;

  //! 返回参数为 U 的点 P、一阶导数 V1 和二阶导数 V2。对于一条直线，V2 是一个模为零的向量。
  Standard_EXPORT void D2(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2) const Standard_OVERRIDE;

  //! 对于一条直线，V2 和 V3 是模为零的向量。
  Standard_EXPORT void D3(const Standard_Real U, gp_Pnt& P, gp_Vec& V1, gp_Vec& V2, gp_Vec& V3) const Standard_OVERRIDE;

  //! 返回的向量给出了导数阶数为 N 的导数值。
  //! 如果 N < 1，则抛出异常。
  Standard_EXPORT gp_Vec DN(const Standard_Real U, const Standard_Integer N) const Standard_OVERRIDE;

  //! 对这条直线应用变换 T。
  Standard_EXPORT void Transform(const gp_Trsf& T) Standard_OVERRIDE;

  //! 返回 <me> 上参数为 U 的点经过变换后的点，在变换后的曲线上的参数。
  //!
  //! me->Transformed(T)->Value(me->TransformedParameter(U,T))
  //!
  //! 与
  //!
  //! me->Value(U).Transformed(T)
  //!
  //! 是同一个点
  //! 此方法返回 <U> * T.ScaleFactor()
  Standard_EXPORT virtual Standard_Real TransformedParameter(const Standard_Real U, const gp_Trsf& T) const Standard_OVERRIDE;

  //! 返回一个系数，用于计算 <me> 上的点经过变换后的点，在变换后的曲线上的参数。
  //!
  //! Transformed(T)->Value(U * ParametricTransformation(T))
  //!
  //! 与
  //!
  //! Value(U).Transformed(T)
  //!
  //! 是同一个点
  //! 此方法返回 T.ScaleFactor()
  Standard_EXPORT virtual Standard_Real ParametricTransformation(const gp_Trsf& T) const Standard_OVERRIDE;

  //! 创建一个新对象，该对象是这条直线的一个副本。
  Standard_EXPORT Handle(Geom_Geometry) Copy() const Standard_OVERRIDE;

  //! 将 me 的内容转储到流中
  Standard_EXPORT virtual void DumpJson(Standard_OStream& theOStream, Standard_Integer theDepth = -1) const Standard_OVERRIDE;

  // 定义标准的运行时类型信息扩展，基类为 Geom_Curve
  DEFINE_STANDARD_RTTIEXT(Geom_Line, Geom_Curve)

protected:

private:

  // 直线的轴放置
  gp_Ax1 pos;
};

#endif // _Geom_Line_HeaderFile