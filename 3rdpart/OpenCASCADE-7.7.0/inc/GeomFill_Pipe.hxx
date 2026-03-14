#ifndef _GeomFill_Pipe_HeaderFile
#define _GeomFill_Pipe_HeaderFile

#include <Adaptor3d_Curve.hxx>
#include <GeomFill_Trihedron.hxx>
#include <GeomAbs_Shape.hxx>
#include <TColGeom_SequenceOfCurve.hxx>
#include <GeomFill_PipeError.hxx>

class Geom_Surface;
class GeomFill_LocationLaw;
class GeomFill_SectionLaw;
class Geom_Curve;
class Geom2d_Curve;
class gp_Dir;

//! 描述了构建管道的函数。管道是通过将一条曲线（截面）沿着另一条曲线（路径）扫掠而构建的。
//! Pipe类提供以下类型的构建方式：
//! - 具有恒定半径圆形截面的管道
//! - 具有恒定截面的管道
//! - 截面在两条给定曲线之间演变的管道
//! 所有标准的特殊情况都会被检测出来，以便在需要时构建平面、圆柱、圆锥、球体、圆环面、线性拉伸面或旋转面。
//! 一般来说，结果是一个B样条曲面（NURBS）。
//! 一个Pipe对象提供了以下框架：
//! - 定义要构建的管道
//! - 实现构建算法
//! - 查看生成的曲面
//! 有几种方法可以实例化一个Pipe：
//! 1) 给出一条路径和一个半径：截面是一个圆。这个位置是路径的第一个点，这个方向是路径在第一个点处的一阶导数。
//!
//! 2) 给出一条路径和一个截面。有不同的选项可用：
//! 2.a) 使用经典的弗伦内三面体
//! - 或者使用修正的弗伦内三面体（以避免扭曲的曲面）
//! - 或者使用一个恒定的三面体，使所有截面都在同一个平面上
//! 2.b) 定义一个恒定的副法线方向，以保持该方向与扫掠曲面上的截面之间的角度不变。
//! 2.c) 通过一个曲面和一条二维曲线来定义路径，该曲面用于定义三面体的法线。这对于保持输入曲面和管道之间的恒定角度很有用。
//!
//! 3) 给出一条路径和两个截面。截面从第一个截面到最后一个截面进行演变。
//!
//! 3) 给出一条路径和N个截面。截面从第一个截面到最后一个截面进行演变。
//!
//! 在一般情况下，结果是一个NURBS。但在某些特殊情况下，我们可以生成平面、圆柱面、球面、圆锥面、圆环面。
//!
//! 结果的自然参数化方式是：
//!
//! U方向沿着截面。
//! V方向沿着路径。
//!
//! 但是，在某些特殊情况下，曲面必须以其他方式构建。
//! 方法 "EchangeUV" 在这些情况下返回false。
class GeomFill_Pipe {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造一个用于构建管道的空算法。使用函数Init来初始化它。
    Standard_EXPORT GeomFill_Pipe();

  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path, const Standard_Real Radius);

  //! 创建一个具有恒定截面（<FirstSection>）和路径（<Path>）的管道。
  //! 选项可以是 - GeomFill_IsCorrectedFrenet
  //! - GeomFill_IsFrenet
  //! - GeomFill_IsConstant
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path, const Handle(Geom_Curve)& FirstSect,
    const GeomFill_Trihedron Option = GeomFill_IsCorrectedFrenet);

  //! 创建一个具有恒定截面（<FirstSection>）和由<Path>和<Support>定义的路径的管道。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom2d_Curve)& Path,
    const Handle(Geom_Surface)& Support,
    const Handle(Geom_Curve)& FirstSect);

  //! 创建一个具有恒定截面（<FirstSection>）、路径<Path>和固定副法线方向<Dir>的管道。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path,
    const Handle(Geom_Curve)& FirstSect, const gp_Dir& Dir);

  //! 创建一个具有演变截面的管道。截面从第一个截面到最后一个截面进行演变。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path,
    const Handle(Geom_Curve)& FirstSect,
    const Handle(Geom_Curve)& LastSect);

  //! 创建一个具有N个截面的管道。截面从第一个截面到最后一个截面进行演变。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path, const TColGeom_SequenceOfCurve& NSections);

  //! 创建一个具有恒定半径和两条引导线的管道。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path, const Handle(Geom_Curve)& Curve1,
    const Handle(Geom_Curve)& Curve2, const Standard_Real Radius);

  //! 创建一个具有恒定半径和两条引导线的管道。
  Standard_EXPORT GeomFill_Pipe(const Handle(Adaptor3d_Curve)& Path, const Handle(Adaptor3d_Curve)& Curve1,
    const Handle(Adaptor3d_Curve)& Curve2, const Standard_Real Radius);

  //! 创建一个具有恒定截面和一条引导线的管道。
  //! 使用函数Perform来构建曲面。
  //! 所有标准的特殊情况都会被检测出来，以便根据路径和截面的各自几何性质，构建平面、圆柱面、圆锥面、球面或圆环面、线性拉伸面或旋转面。
  //! 在一般情况下，结果是一个通过逼近一系列截面而构建的B样条曲面（NURBS），其中：
  //! - 截面的数量N由算法根据路径和截面的各自几何形状自动选择。N大于或等于2；
  //! - N个点Pi（i的范围是[1, N]）沿着曲线Path从其第一个点到终点以规则的间隔定义。在每个点Pi处，计算一个以Pi为原点的坐标系Ti，并且路径的切向和法向向量定义了它的两个坐标轴。
  //! 在具有恒定圆形截面的管道的情况下，第一个截面是一个半径为Radius的圆，圆心位于Path的原点，并且其 "Z轴 "与Path原点处的切向向量对齐。在具有恒定截面的管道的情况下，第一个截面是曲线FirstSect。在这两种情况下，第i个截面（i大于1的值）是通过将这个第一个截面的副本应用于将坐标系T1转换为坐标系Ti的几何变换而得到的。
  //! 在具有演变截面的情况下，首先计算N - 2个中间曲线Si（如果N大于2，并且i的范围是[2, N - 1]），其几何形状从曲线S1 = FirstSect到曲线SN = LastSect规则地演变。第一个截面是FirstSect，第i个截面（i大于1的值）是通过将曲线Si应用于将坐标系T1转换为坐标系Ti的几何变换而得到的。
  Standard_EXPORT GeomFill_Pipe(const Handle(Geom_Curve)& Path, const Handle(Adaptor3d_Curve)& Guide,
    const Handle(Geom_Curve)& FirstSect, const Standard_Boolean ByACR, const Standard_Boolean rotat);

  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path, const Standard_Real Radius);

  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path,
    const Handle(Geom_Curve)& FirstSect, const GeomFill_Trihedron Option = GeomFill_IsCorrectedFrenet);

  Standard_EXPORT void Init(const Handle(Geom2d_Curve)& Path,
    const Handle(Geom_Surface)& Support, const Handle(Geom_Curve)& FirstSect);

  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path,
    const Handle(Geom_Curve)& FirstSect, const gp_Dir& Dir);

  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path,
    const Handle(Geom_Curve)& FirstSect, const Handle(Geom_Curve)& LastSect);

  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path, const TColGeom_SequenceOfCurve& NSections);

  //! 创建一个具有恒定半径和两条引导线的管道。
  Standard_EXPORT void Init(const Handle(Adaptor3d_Curve)& Path,
    const Handle(Adaptor3d_Curve)& Curve1, const Handle(Adaptor3d_Curve)& Curve2, const Standard_Real Radius);

  //! 初始化此管道算法以构建以下曲面：
  //! - 沿着路径Path具有恒定圆形截面（半径为Radius）的管道，或者
  //! - 沿着路径Path具有恒定截面FirstSect的管道，或者
  //! - 沿着路径Path截面从FirstSect演变到LastSect的管道。
  //! 使用函数Perform来构建曲面。
  //! 注意：构造函数下给出了生成曲面的描述。
  Standard_EXPORT void Init(const Handle(Geom_Curve)& Path,
    const Handle(Adaptor3d_Curve)& Guide, const Handle(Geom_Curve)& FirstSect,
    const Standard_Boolean ByACR, const Standard_Boolean rotat);

  //! 构建在初始化此算法时定义的管道。构造函数下给出了生成曲面的描述。
  //! 如果WithParameters（默认为false）设置为true，逼近算法（仅在构建B样条曲面的一般情况下使用）将构建一个u参数与路径的参数相对应的曲面。
  //! 异常：如果无法根据数据构建曲面，则抛出Standard_ConstructionError。
  //! 警告：这是旧的Perform方法，建议使用下一个方法。
  Standard_EXPORT void Perform(const Standard_Boolean WithParameters = Standard_False,
    const Standard_Boolean myPolynomial = Standard_False);

  //! 检测特殊情况并计算曲面。
  //! 如果没有检测到特殊情况，我们将根据公差<Tol>、连续性<Conti>、最大度数<MaxDegree>、最大段数<NbMaxSegment>和脊柱参数化进行逼近。
  //! 如果我们无法使用这些数据创建曲面
  Standard_EXPORT void Perform(const Standard_Real Tol, const Standard_Boolean Polynomial,
    const GeomAbs_Shape Conti = GeomAbs_C1, const Standard_Integer MaxDegree = 11,
    const Standard_Integer NbMaxSegment = 30);

  //! 返回此算法构建的曲面。
  //! 警告：在曲面构建完成之前不要使用此函数（在这种情况下，该函数将返回一个空句柄）。
  const Handle(Geom_Surface)& Surface() const;

  //! 此算法构建的曲面的u参数方向通常对应于沿着路径的演变，而v参数方向对应于沿着截面的演变。
  //! 然而，在构建某些特定的Geom曲面（通常是圆柱面、旋转面等）时，这个规则不适用，因为这些曲面的参数化是相反的。
  //! ExchangeUV函数会检查这种情况，并在所有这些特定情况下返回true。
  //! 警告：在曲面构建完成之前不要使用此函数。
  Standard_Boolean ExchangeUV() const;

  //! 设置一个标志，尝试尽可能多地创建平面、圆柱等。默认值为<Standard_False>。
  void GenerateParticularCase(const Standard_Boolean B);

  //! 返回该标志。
  Standard_Boolean GenerateParticularCase() const;

  //! 返回逼近误差。如果曲面是平面、圆柱等，这个误差可以为0。
  Standard_Real ErrorOnSurf() const;

  //! 返回是否完成了逼近。
  Standard_Boolean IsDone() const;

  //! 返回执行状态
  GeomFill_PipeError GetStatus() const {
    return myStatus;
  }

protected:

private:

  Standard_EXPORT void Init();

  //! 结果（<mySurface>）是一个逼近结果。使用<SweepSectionGenerator>来完成这个逼近。
  //! 如果<WithParameters>设置为<Standard_True>，逼近将根据脊柱参数化进行。
  Standard_EXPORT void ApproxSurf(const Standard_Boolean WithParameters);

  Standard_EXPORT Standard_Boolean KPartT4();

  GeomFill_PipeError myStatus;//!< 执行状态
  Standard_Real myRadius;
  Standard_Real myError;
  Handle(Adaptor3d_Curve) myAdpPath;
  Handle(Adaptor3d_Curve) myAdpFirstSect;
  Handle(Adaptor3d_Curve) myAdpLastSect;
  Handle(Geom_Surface) mySurface;
  Handle(GeomFill_LocationLaw) myLoc;
  Handle(GeomFill_SectionLaw) mySec;
  Standard_Integer myType;
  Standard_Boolean myExchUV;
  Standard_Boolean myKPart;
  Standard_Boolean myPolynomial;
};

#include <GeomFill_Pipe.lxx>

#endif // _GeomFill_Pipe_HeaderFile