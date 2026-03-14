#ifndef _BRepAdaptor_Surface_HeaderFile
#define _BRepAdaptor_Surface_HeaderFile

#include <GeomAdaptor_Surface.hxx>
#include <GeomAbs_Shape.hxx>
#include <GeomAbs_SurfaceType.hxx>
#include <gp_Trsf.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TopoDS_Face.hxx>

class gp_Pnt;
class gp_Vec;
class gp_Pln;
class gp_Cylinder;
class gp_Cone;
class gp_Sphere;
class gp_Torus;
class Geom_BezierSurface;
class Geom_BSplineSurface;
class gp_Ax1;
class gp_Dir;

DEFINE_STANDARD_HANDLE(BRepAdaptor_Surface, Adaptor3d_Surface)

//! BRepAdaptor中的Surface类允许将BRep拓扑中的Face（面）
//! 当作3D曲面来使用。
//!
//! 它具备Adaptor3d中Surface类的所有方法。
//!
//! 可通过Face创建或初始化该类。它会考虑局部坐标系。
//!
//! u、v参数范围为约束范围内的最大最小值，除非约束标志被设为false。
class BRepAdaptor_Surface : public Adaptor3d_Surface {
  DEFINE_STANDARD_RTTIEXT(BRepAdaptor_Surface, Adaptor3d_Surface)
public:

  //! 创建一个未定义的曲面，未加载任何面。
  Standard_EXPORT BRepAdaptor_Surface();

  //! 创建一个曲面，用于访问<F>的几何信息。
  //! 若<Restriction>为true，则参数范围为
  //! 约束在UV空间中的参数范围。
  Standard_EXPORT BRepAdaptor_Surface(const TopoDS_Face& F, const Standard_Boolean R = Standard_True);

  //! 适配体的浅拷贝
  Standard_EXPORT virtual Handle(Adaptor3d_Surface) ShallowCopy() const Standard_OVERRIDE;

  //! 将曲面设置为<F>的几何信息。
  Standard_EXPORT void Initialize(const TopoDS_Face& F, const Standard_Boolean Restriction = Standard_True);

  //! 返回曲面。
  Standard_EXPORT const GeomAdaptor_Surface& Surface() const;

  //! 返回曲面（可修改）。
  Standard_EXPORT GeomAdaptor_Surface& ChangeSurface();

  //! 返回曲面的坐标系变换。
  Standard_EXPORT const gp_Trsf& Trsf() const;

  //! 返回面。
  Standard_EXPORT const TopoDS_Face& Face() const;

  //! 返回面的公差。
  Standard_EXPORT Standard_Real Tolerance() const;

  //! 返回U参数的最小值
  virtual Standard_Real FirstUParameter() const Standard_OVERRIDE { return mySurf.FirstUParameter(); }

  //! 返回U参数的最大值
  virtual Standard_Real LastUParameter() const Standard_OVERRIDE { return mySurf.LastUParameter(); }

  //! 返回V参数的最小值
  virtual Standard_Real FirstVParameter() const Standard_OVERRIDE { return mySurf.FirstVParameter(); }

  //! 返回V参数的最大值
  virtual Standard_Real LastVParameter() const Standard_OVERRIDE { return mySurf.LastVParameter(); }

  //! 返回U方向的连续性
  virtual GeomAbs_Shape UContinuity() const Standard_OVERRIDE { return mySurf.UContinuity(); }

  //! 返回V方向的连续性
  virtual GeomAbs_Shape VContinuity() const Standard_OVERRIDE { return mySurf.VContinuity(); }

  //! 若有必要，将曲面在U方向按连续性<S>分割为多个区间。
  //! 并返回区间数量。
  virtual Standard_Integer NbUIntervals(const GeomAbs_Shape theSh) const Standard_OVERRIDE { return mySurf.NbUIntervals(theSh); }

  //! 若有必要，将曲面在V方向按连续性<S>分割为多个区间。
  //! 并返回区间数量。
  virtual Standard_Integer NbVIntervals(const GeomAbs_Shape theSh) const Standard_OVERRIDE { return mySurf.NbVIntervals(theSh); }

  //! 返回U方向上具有要求连续性的区间。
  Standard_EXPORT void UIntervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 返回V方向上具有要求连续性的区间。
  Standard_EXPORT void VIntervals(TColStd_Array1OfReal& T, const GeomAbs_Shape S) const Standard_OVERRIDE;

  //! 返回在U方向上从<First>到<Last>修剪后的曲面。
  //! <Tol>用于检测3D点是否重合。
  //! 若<First> >= <Last>，返回空曲面。
  Standard_EXPORT Handle(Adaptor3d_Surface) UTrim(const Standard_Real First, const Standard_Real Last, const Standard_Real Tol) const Standard_OVERRIDE;

  //! 返回在V方向上从<First>到<Last>修剪后的曲面。
  //! <Tol>用于检测3D点是否重合。
  //! 若<First> >= <Last>，返回空曲面。
  Standard_EXPORT Handle(Adaptor3d_Surface) VTrim(const Standard_Real First, const Standard_Real Last, const Standard_Real Tol) const Standard_OVERRIDE;

  //! 判断曲面在U方向是否闭合
  virtual Standard_Boolean IsUClosed() const Standard_OVERRIDE { return mySurf.IsUClosed(); }

  //! 判断曲面在V方向是否闭合
  virtual Standard_Boolean IsVClosed() const Standard_OVERRIDE { return mySurf.IsVClosed(); }

  //! 判断曲面在U方向是否周期
  virtual Standard_Boolean IsUPeriodic() const Standard_OVERRIDE { return mySurf.IsUPeriodic(); }

  //! 返回U方向的周期
  virtual Standard_Real UPeriod() const Standard_OVERRIDE { return mySurf.UPeriod(); }

  //! 判断曲面在V方向是否周期
  virtual Standard_Boolean IsVPeriodic() const Standard_OVERRIDE { return mySurf.IsVPeriodic(); }

  //! 返回V方向的周期
  virtual Standard_Real VPeriod() const Standard_OVERRIDE { return mySurf.VPeriod(); }

  //! 计算曲面上参数U、V对应的点。
  //! 提示：使用GeomLib::NormEstim()计算指定（U，V）点处的曲面法向。
  Standard_EXPORT gp_Pnt Value(const Standard_Real U, const Standard_Real V) const Standard_OVERRIDE;

  //! 计算曲面上参数U、V对应的点。
  Standard_EXPORT void D0(const Standard_Real U, const Standard_Real V, gp_Pnt& P) const Standard_OVERRIDE;

  //! 计算曲面上参数U、V对应的点及一阶导数。
  //! 若当前区间的连续性不是C1，则抛出异常。
  //!
  //! 提示：使用GeomLib::NormEstim()计算指定（U，V）点处的曲面法向。
  Standard_EXPORT void D1(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V) const Standard_OVERRIDE;

  //! 计算曲面上参数U、V对应的点及一、二阶导数。
  //! 若当前区间的连续性不是C2，则抛出异常。
  Standard_EXPORT void D2(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV) const Standard_OVERRIDE;

  //! 计算曲面上参数U、V对应的点及一、二、三阶导数。
  //! 若当前区间的连续性不是C3，则抛出异常。
  Standard_EXPORT void D3(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV, gp_Vec& D3U, gp_Vec& D3V, gp_Vec& D3UUV, gp_Vec& D3UVV) const Standard_OVERRIDE;

  //! 计算点P(U, V)处U方向N阶和V方向M阶的导数。
  //! 若当前U区间的连续性不足CNu或V区间的连续性不足CNv，则抛出异常。
  //! 若Nu + Nv < 1或Nu < 0或Nv < 0，则抛出异常。
  Standard_EXPORT gp_Vec DN(const Standard_Real U, const Standard_Real V, const Standard_Integer Nu, const Standard_Integer Nv) const Standard_OVERRIDE;

  //! 返回与3D空间分辨率<R3d>对应的U方向参数分辨率。
  virtual Standard_Real UResolution(const Standard_Real theR3d) const Standard_OVERRIDE { return mySurf.UResolution(theR3d); }

  //! 返回与3D空间分辨率<R3d>对应的V方向参数分辨率。
  virtual Standard_Real VResolution(const Standard_Real theR3d) const Standard_OVERRIDE { return mySurf.VResolution(theR3d); }

  //! 返回曲面类型：平面、圆柱面、
  //! 圆锥面、球面、环面、贝塞尔曲面、
  //! B样条曲面、旋转曲面、
  //! 拉伸曲面、其他曲面
  virtual GeomAbs_SurfaceType GetType() const Standard_OVERRIDE { return mySurf.GetType(); }

  //! 返回平面（若曲面类型为平面）
  Standard_EXPORT gp_Pln Plane() const Standard_OVERRIDE;

  //! 返回圆柱面（若曲面类型为圆柱面）
  Standard_EXPORT gp_Cylinder Cylinder() const Standard_OVERRIDE;

  //! 返回圆锥面（若曲面类型为圆锥面）
  Standard_EXPORT gp_Cone Cone() const Standard_OVERRIDE;

  //! 返回球面（若曲面类型为球面）
  Standard_EXPORT gp_Sphere Sphere() const Standard_OVERRIDE;

  //! 返回环面（若曲面类型为环面）
  Standard_EXPORT gp_Torus Torus() const Standard_OVERRIDE;

  //! 返回U方向的次数
  virtual Standard_Integer UDegree() const Standard_OVERRIDE { return mySurf.UDegree(); }

  //! 返回U方向的极点数量
  virtual Standard_Integer NbUPoles() const Standard_OVERRIDE { return mySurf.NbUPoles(); }

  //! 返回V方向的次数
  virtual Standard_Integer VDegree() const Standard_OVERRIDE { return mySurf.VDegree(); }

  //! 返回V方向的极点数量
  virtual Standard_Integer NbVPoles() const Standard_OVERRIDE { return mySurf.NbVPoles(); }

  //! 返回U方向的节点数量
  virtual Standard_Integer NbUKnots() const Standard_OVERRIDE { return mySurf.NbUKnots(); }

  //! 返回V方向的节点数量
  virtual Standard_Integer NbVKnots() const Standard_OVERRIDE { return mySurf.NbVKnots(); }

  //! 判断U方向是否为有理
  virtual Standard_Boolean IsURational() const Standard_OVERRIDE { return mySurf.IsURational(); }

  //! 判断V方向是否为有理
  virtual Standard_Boolean IsVRational() const Standard_OVERRIDE { return mySurf.IsVRational(); }

  //! 返回贝塞尔曲面（若曲面类型为贝塞尔曲面）
  Standard_EXPORT Handle(Geom_BezierSurface) Bezier() const Standard_OVERRIDE;

  //! 警告：这将复制B样条曲面，
  //! 因为会对其应用myTsrf变换。
  //! 使用此方法时需注意。
  //! 返回B样条曲面（若曲面类型为B样条曲面）
  Standard_EXPORT Handle(Geom_BSplineSurface) BSpline() const Standard_OVERRIDE;

  //! 返回旋转轴（若曲面类型为旋转曲面）
  Standard_EXPORT gp_Ax1 AxeOfRevolution() const Standard_OVERRIDE;

  //! 返回方向（若曲面类型为拉伸曲面）
  Standard_EXPORT gp_Dir Direction() const Standard_OVERRIDE;

  //! 仅用于拉伸曲面和旋转曲面
  //! 警告：这将复制基础曲线，
  //! 因为会对其应用myTrsf变换。
  //! 使用此方法时需注意。
  Standard_EXPORT Handle(Adaptor3d_Curve) BasisCurve() const Standard_OVERRIDE;

  //! 返回基础曲面（用于偏移曲面等）
  Standard_EXPORT Handle(Adaptor3d_Surface) BasisSurface() const Standard_OVERRIDE;

  //! 返回偏移值（用于偏移曲面）
  Standard_EXPORT Standard_Real OffsetValue() const Standard_OVERRIDE;

private:

  GeomAdaptor_Surface mySurf;  // 几何适配曲面
  gp_Trsf myTrsf;              // 变换
  TopoDS_Face myFace;          // 面

};

#endif // _BRepAdaptor_Surface_HeaderFile