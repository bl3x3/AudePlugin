#ifndef _Geom_Surface_HeaderFile
#define _Geom_Surface_HeaderFile

#include <Geom_Curve.hxx>

class gp_Trsf;          // 几何变换类
class gp_GTrsf2d;       // 二维几何变换类
class gp_Pnt;           // 三维点类
class gp_Vec;           // 三维向量类

class Geom_Surface;
DEFINE_STANDARD_HANDLE(Geom_Surface, Geom_Geometry)

//! 描述三维空间中曲面的公共行为
//! Geom包提供了许多具体派生曲面的实现，
//! 如平面、圆柱、圆锥、球体、圆环、线性拉伸曲面、
//! 旋转曲面、Bezier曲面、BSpline曲面等。
//! 这些曲面的关键特征是参数化的。
//! Geom_Surface类实现以下功能：
//! - 如何使用曲面的参数方程计算参数(u, v)对应的点，
//!   并在此点计算一阶、二阶...N阶导数；
//! - 如何获取曲面在每个参数方向上的全局信息
//!   （如连续阶数、是否闭合、周期性、参数范围等）；
//! - 当对曲面应用几何变换或修改方向时，参数如何变化。
//!
//! 注意：所有曲面必须具有几何连续性，且至少为"C0"连续。
//! 通常连续性在构造时或曲线编辑时检查，
//! 若不满足则会在文档中明确说明。
//!
//! 警告：
//! Geom包不阻止构造零面积曲面或自相交曲面。
class Geom_Surface : public Geom_Geometry {

public:

  //! 反转曲面的U参数方向
  //! 曲面的参数范围保持不变
  Standard_EXPORT virtual void UReverse() = 0;

  //! 反转曲面的U参数方向并返回副本
  //! 曲面的参数范围保持不变
  Standard_NODISCARD Standard_EXPORT Handle(Geom_Surface) UReversed() const;

  //! 返回反转U方向后曲面的参数值
  //! @code
  //!   me->UReversed()->Value(me->UReversedParameter(U),V)
  //! @endcode
  //! 与以下表达式表示同一点：
  //! @code
  //!   me->Value(U,V)
  //! @endcode
  Standard_EXPORT virtual Standard_Real UReversedParameter(const Standard_Real U) const = 0;

  //! 反转曲面的V参数方向
  //! 曲面的参数范围保持不变
  Standard_EXPORT virtual void VReverse() = 0;

  //! 反转曲面的V参数方向并返回副本
  //! 曲面的参数范围保持不变
  Standard_NODISCARD Standard_EXPORT Handle(Geom_Surface) VReversed() const;

  //! 返回反转V方向后曲面的参数值
  //! @code
  //!   me->VReversed()->Value(U,me->VReversedParameter(V))
  //! @endcode
  //! 与以下表达式表示同一点：
  //! @code
  //!   me->Value(U,V)
  //! @endcode
  Standard_EXPORT virtual Standard_Real VReversedParameter(const Standard_Real V) const = 0;

  //! 计算变换后曲面的参数值
  //! @code
  //!   me->Transformed(T)->Value(U',V')
  //! @endcode
  //! 与以下表达式表示同一点：
  //! @code
  //!   me->Value(U,V).Transformed(T)
  //! @endcode
  //! 其中U', V'通过调用本函数计算得到
  //! 本函数不会修改输入的U和V参数值
  //!
  //! 可重定义（例如平面、圆柱、圆锥、旋转曲面、拉伸曲面）
  Standard_EXPORT virtual void TransformParameters(Standard_Real& U, Standard_Real& V, const gp_Trsf& T) const;

  //! 返回用于计算变换后曲面参数的二维变换
  //! @code
  //!   me->Transformed(T)->Value(U',V')
  //! @endcode
  //! 与以下表达式表示同一点：
  //! @code
  //!   me->Value(U,V).Transformed(T)
  //! @endcode
  //! 其中U', V'通过本函数返回的二维变换计算得到
  //! 默认返回恒等变换
  //!
  //! 可重定义（例如平面、圆柱、圆锥、旋转曲面、拉伸曲面）
  Standard_EXPORT virtual gp_GTrsf2d ParametricTransformation(const gp_Trsf& T) const;

  //! 返回曲面的参数范围U1, U2, V1, V2
  //! 若曲面无限延伸，可能返回Precision::Infinite（而非Standard_Real::LastReal）
  Standard_EXPORT virtual void Bounds(Standard_Real& U1, Standard_Real& U2, Standard_Real& V1, Standard_Real& V2) const = 0;

  //! 检查曲面在U参数方向是否闭合
  //! 若对于参数范围uFirst到uLast，
  //! 对任意v参数，点P(uFirst, v)与P(uLast, v)的距离
  //! 小于等于gp::Resolution()，则返回true
  Standard_EXPORT virtual Standard_Boolean IsUClosed() const = 0;

  //! 检查曲面在V参数方向是否闭合
  //! 若对于参数范围vFirst到vLast，
  //! 对任意u参数，点P(u, vFirst)与P(u, vLast)的距离
  //! 小于等于gp::Resolution()，则返回true
  Standard_EXPORT virtual Standard_Boolean IsVClosed() const = 0;

  //! 检查曲面在U参数方向是否周期性
  //! 返回true当且仅当：
  //! - 曲面在U方向闭合，且
  //! - 存在常数T，使得点P(u, v)与P(u+T, v)的距离
  //!   小于等于gp::Resolution()
  //!
  //! 注：T为U方向的参数周期
  Standard_EXPORT virtual Standard_Boolean IsUPeriodic() const = 0;

  //! 返回曲面在U参数方向的周期
  //! 若曲面非U周期则抛出异常
  Standard_EXPORT virtual Standard_Real UPeriod() const;

  //! 检查曲面在V参数方向是否周期性
  //! 返回true当且仅当：
  //! - 曲面在V方向闭合，且
  //! - 存在常数T，使得点P(u, v)与P(u, v+T)的距离
  //!   小于等于gp::Resolution()
  //!
  //! 注：T为V方向的参数周期
  Standard_EXPORT virtual Standard_Boolean IsVPeriodic() const = 0;

  //! 返回曲面在V参数方向的周期
  //! 若曲面非V周期则抛出异常
  Standard_EXPORT virtual Standard_Real VPeriod() const;

  //! 计算U等参数曲线
  Standard_EXPORT virtual Handle(Geom_Curve) UIso(const Standard_Real U) const = 0;

  //! 计算V等参数曲线
  Standard_EXPORT virtual Handle(Geom_Curve) VIso(const Standard_Real V) const = 0;

  //! 返回曲面在U和V方向的全局连续性
  //! - C0：仅几何连续
  //! - C1：一阶导数连续
  //! - C2：二阶导数连续
  //! - C3：三阶导数连续
  //! - G1：切线连续
  //! - G2：曲率连续
  //! - CN：无穷阶连续
  //!
  //! 示例：若曲面在V方向C1连续，在U方向C2连续，返回C1
  Standard_EXPORT virtual GeomAbs_Shape Continuity() const = 0;

  //! 检查曲面在U参数方向是否具有N阶连续性
  //! 若N<0则抛出异常
  Standard_EXPORT virtual Standard_Boolean IsCNu(const Standard_Integer N) const = 0;

  //! 检查曲面在V参数方向是否具有N阶连续性
  //! 若N<0则抛出异常
  Standard_EXPORT virtual Standard_Boolean IsCNv(const Standard_Integer N) const = 0;

  //! 计算参数(U, V)对应的点
  //!
  //! 仅在"OffsetSurface"无法计算当前点时抛出异常
  Standard_EXPORT virtual void D0(const Standard_Real U, const Standard_Real V, gp_Pnt& P) const = 0;


  //! 计算点P及U、V方向的一阶导数
  //! 若曲面非C1连续则抛出异常
  //!
  //! 提示：使用GeomLib::NormEstim()计算指定点的曲面法向量
  Standard_EXPORT virtual void D1(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V) const = 0;

  //! 计算点P及U、V方向的一阶、二阶导数
  //! 若曲面非C2连续则抛出异常
  Standard_EXPORT virtual void D2(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV) const = 0;

  //! 计算点P及U、V方向的一阶、二阶、三阶导数
  //! 若曲面非C2连续则抛出异常
  Standard_EXPORT virtual void D3(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV, gp_Vec& D3U, gp_Vec& D3V, gp_Vec& D3UUV, gp_Vec& D3UVV) const = 0;

  //! 计算U方向Nu阶、V方向Nv阶的导数
  //!
  //! 若曲面在U方向不满足CNu连续或V方向不满足CNv连续则抛出异常
  //! 若Nu+Nv<1或Nu<0或Nv<0则抛出异常
  Standard_EXPORT virtual gp_Vec DN(const Standard_Real U, const Standard_Real V, const Standard_Integer Nu, const Standard_Integer Nv) const = 0;

  //! 计算参数(U, V)对应的点（通过D0实现）
  //!
  //! 提示：使用GeomLib::NormEstim()计算指定点的曲面法向量
  //! 仅在"OffsetSurface"无法计算当前点时抛出异常
  Standard_EXPORT gp_Pnt Value(const Standard_Real U, const Standard_Real V) const;

  //! 将对象内容转储到流中
  Standard_EXPORT virtual void DumpJson(Standard_OStream& theOStream, Standard_Integer theDepth = -1) const Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(Geom_Surface, Geom_Geometry)

};

#endif // _Geom_Surface_HeaderFile