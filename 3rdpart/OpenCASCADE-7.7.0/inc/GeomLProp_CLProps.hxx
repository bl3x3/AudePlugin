#ifndef _GeomLProp_CLProps_HeaderFile
#define _GeomLProp_CLProps_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Real.hxx>
#include <Standard_Integer.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>
#include <gp_Dir.hxx>
#include <LProp_Status.hxx>
#include <Standard_Boolean.hxx>
class Geom_Curve;
class LProp_BadContinuity;
class Standard_DomainError;
class Standard_OutOfRange;
class LProp_NotDefined;
class gp_Vec;
class gp_Pnt;
class gp_Dir;
class GeomLProp_CurveTool;

// 定义GeomLProp_CLProps类，用于计算曲线的局部属性
class GeomLProp_CLProps {
public:

  DEFINE_STANDARD_ALLOC

    //! 初始化曲线 <C> 的局部属性
    //! 同时计算当前点和导数，这样可以优化计算时间。
    //! <N> 表示要进行的最大求导次数（0、1、2 或 3）。例如，若仅计算切线，N 应设为 1。
    //! <Resolution> 是线性公差（用于测试向量是否为零）。
    Standard_EXPORT GeomLProp_CLProps(const Handle(Geom_Curve)& C, const Standard_Integer N, const Standard_Real Resolution);

  //! 与前一个构造函数相同，但这里将参数设置为 <U>。
  //! 所有计算都将与 <C> 和 <U> 相关。
  Standard_EXPORT GeomLProp_CLProps(const Handle(Geom_Curve)& C, const Standard_Real U, const Standard_Integer N, const Standard_Real Resolution);

  //! 与前一个构造函数相同，但这里将参数设置为 <U>，并且曲线通过 SetCurve 进行设置。
  //! 曲线可以有一个空的构造函数。
  //! 当完成“set”函数调用后，所有计算都将与 <C> 和 <U> 相关。
  Standard_EXPORT GeomLProp_CLProps(const Standard_Integer N, const Standard_Real Resolution);

  //! 为参数值 <U> 初始化曲线的局部属性。
  Standard_EXPORT void SetParameter(const Standard_Real U);

  //! 为新曲线初始化局部属性。
  Standard_EXPORT void SetCurve(const Handle(Geom_Curve)& C);

  //! 返回点。
  Standard_EXPORT const gp_Pnt& Value() const;

  //! 返回一阶导数。
  //! 如果尚未计算导数，则进行计算。
  Standard_EXPORT const gp_Vec& D1();

  //! 返回二阶导数。
  //! 如果尚未计算导数，则进行计算。
  Standard_EXPORT const gp_Vec& D2();

  //! 返回三阶导数。
  //! 如果尚未计算导数，则进行计算。
  Standard_EXPORT const gp_Vec& D3();

  //! 如果切线已定义，则返回 True。
  //! 例如，如果前三阶导数都为零，则切线未定义。
  Standard_EXPORT Standard_Boolean IsTangentDefined();

  //! 输出切线方向 <D>
  Standard_EXPORT void Tangent(gp_Dir& D);

  //! 返回曲率。
  Standard_EXPORT Standard_Real Curvature();

  //! 返回法线方向 <N>。
  Standard_EXPORT void Normal(gp_Dir& N);

  //! 返回曲率中心 <P>。
  Standard_EXPORT void CentreOfCurvature(gp_Pnt& P);

protected:

private:

  Handle(Geom_Curve) myCurve;  // 存储曲线的句柄
  Standard_Real myU;           // 曲线参数值
  Standard_Integer myDerOrder; // 求导阶数
  Standard_Real myCN;          // 曲率相关值
  Standard_Real myLinTol;      // 线性公差
  gp_Pnt myPnt;                // 点
  gp_Vec myDerivArr[3];        // 存储导数的数组
  gp_Dir myTangent;            // 切线方向
  Standard_Real myCurvature;   // 曲率
  LProp_Status myTangentStatus; // 切线状态
  Standard_Integer mySignificantFirstDerivativeOrder; // 有效一阶导数的阶数
};

#endif // _GeomLProp_CLProps_HeaderFile    