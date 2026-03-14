#ifndef _GeomLProp_SLProps_HeaderFile
#define _GeomLProp_SLProps_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Integer.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>
#include <gp_Dir.hxx>
#include <LProp_Status.hxx>
class Geom_Surface;
class LProp_BadContinuity;
class Standard_DomainError;
class Standard_OutOfRange;
class LProp_NotDefined;
class GeomLProp_SurfaceTool;
class gp_Pnt;
class gp_Vec;
class gp_Dir;

class GeomLProp_SLProps {
public:

  DEFINE_STANDARD_ALLOC

    //! 初始化曲面<S>在参数值(<U>, <V>)处的局部属性。
    //! 当前点和导数会同时计算，从而优化计算时间。
    //! <N>表示要计算的最大导数阶数(0、1或2)。例如，若只需计算切线，N应设为1。
    //! <Resolution>是线性公差(用于测试向量是否为零向量)。
    Standard_EXPORT GeomLProp_SLProps(const Handle(Geom_Surface)& S, const Standard_Real U, const Standard_Real V, const Standard_Integer N, const Standard_Real Resolution);

  //! 与前一个构造函数相同，但不设置参数<U>和<V>的值。
  Standard_EXPORT GeomLProp_SLProps(const Handle(Geom_Surface)& S, const Standard_Integer N, const Standard_Real Resolution);

  //! 与前一个构造函数相同，但不设置参数<U>、<V>和曲面的值。
  //! 曲面可以使用空构造函数。
  Standard_EXPORT GeomLProp_SLProps(const Standard_Integer N, const Standard_Real Resolution);

  //! 为新曲面初始化曲面S的局部属性。
  Standard_EXPORT void SetSurface(const Handle(Geom_Surface)& S);

  //! 为新的参数值(<U>, <V>)初始化曲面S的局部属性。
  Standard_EXPORT void SetParameters(const Standard_Real U, const Standard_Real V);

  //! 返回点。
  Standard_EXPORT const gp_Pnt& Value() const;

  //! 返回一阶U导数。
  //! 如果尚未计算导数，则会先进行计算。
  Standard_EXPORT const gp_Vec& D1U();

  //! 返回一阶V导数。
  //! 如果尚未计算导数，则会先进行计算。
  Standard_EXPORT const gp_Vec& D1V();

  //! 返回二阶U导数。
  //! 如果尚未计算导数，则会先进行计算。
  Standard_EXPORT const gp_Vec& D2U();

  //! 返回二阶V导数。
  //! 如果尚未计算导数，则会先进行计算。
  Standard_EXPORT const gp_Vec& D2V();

  //! 返回二阶UV混合导数。
  //! 如果尚未计算导数，则会先进行计算。
  Standard_EXPORT const gp_Vec& DUV();

  //! 如果U方向切线已定义，则返回True。
  //! 例如，如果前两个U方向导数均为零，则切线未定义。
  Standard_EXPORT Standard_Boolean IsTangentUDefined();

  //! 返回等V线上的切线方向<D>。
  Standard_EXPORT void TangentU(gp_Dir& D);

  //! 如果V方向切线已定义，则返回True。
  //! 例如，如果前两个V方向导数均为零，则切线未定义。
  Standard_EXPORT Standard_Boolean IsTangentVDefined();

  //! 返回等V线上的切线方向<D>。
  Standard_EXPORT void TangentV(gp_Dir& D);

  //! 判断法线是否已定义。
  Standard_EXPORT Standard_Boolean IsNormalDefined();

  //! 返回法线方向。
  Standard_EXPORT const gp_Dir& Normal();

  //! 如果曲率已定义，则返回True。
  Standard_EXPORT Standard_Boolean IsCurvatureDefined();

  //! 如果该点是脐点(即曲率恒定)，则返回True。
  Standard_EXPORT Standard_Boolean IsUmbilic();

  //! 返回最大曲率。
  Standard_EXPORT Standard_Real MaxCurvature();

  //! 返回最小曲率。
  Standard_EXPORT Standard_Real MinCurvature();

  //! 返回最大和最小曲率方向<MaxD>和<MinD>。
  Standard_EXPORT void CurvatureDirections(gp_Dir& MaxD, gp_Dir& MinD);

  //! 返回平均曲率。
  Standard_EXPORT Standard_Real MeanCurvature();

  //! 返回高斯曲率。
  Standard_EXPORT Standard_Real GaussianCurvature();

protected:

private:

  Handle(Geom_Surface) mySurf;        // 曲面
  Standard_Real myU;                  // U参数
  Standard_Real myV;                  // V参数
  Standard_Integer myDerOrder;        // 导数阶数
  Standard_Integer myCN;              // 连续性阶数
  Standard_Real myLinTol;             // 线性公差
  gp_Pnt myPnt;                       // 点
  gp_Vec myD1u;                       // 一阶U导数
  gp_Vec myD1v;                       // 一阶V导数
  gp_Vec myD2u;                       // 二阶U导数
  gp_Vec myD2v;                       // 二阶V导数
  gp_Vec myDuv;                       // 二阶UV混合导数
  gp_Dir myNormal;                    // 法线方向
  Standard_Real myMinCurv;            // 最小曲率
  Standard_Real myMaxCurv;            // 最大曲率
  gp_Dir myDirMinCurv;                // 最小曲率方向
  gp_Dir myDirMaxCurv;                // 最大曲率方向
  Standard_Real myMeanCurv;           // 平均曲率
  Standard_Real myGausCurv;           // 高斯曲率
  Standard_Integer mySignificantFirstDerivativeOrderU;  // U方向有效一阶导数阶数
  Standard_Integer mySignificantFirstDerivativeOrderV;  // V方向有效一阶导数阶数
  LProp_Status myUTangentStatus;      // U方向切线状态
  LProp_Status myVTangentStatus;      // V方向切线状态
  LProp_Status myNormalStatus;        // 法线状态
  LProp_Status myCurvatureStatus;     // 曲率状态
};

#endif // _GeomLProp_SLProps_HeaderFile