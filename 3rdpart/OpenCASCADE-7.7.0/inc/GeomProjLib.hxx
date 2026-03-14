#ifndef _GeomProjLib_HeaderFile
#define _GeomProjLib_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Real.hxx>
#include <Standard_Boolean.hxx>
class Geom2d_Curve;
class Geom_Curve;
class Geom_Surface;
class Geom_Plane;
class gp_Dir;

//! 曲线在曲面上的投影工具类
class GeomProjLib {
public:

  DEFINE_STANDARD_ALLOC

    //! 计算3D曲线在曲面上的2D参数曲线
    //! (使用GeomProjLib_ProjectedCurve类)
    //! 3D曲线在参数范围[First, Last]内进行处理
    //! <Tolerance>作为输入参数，用于投影需要近似计算的情况
    //! 在这种情况下，实际达到的精度会作为输出值设置到<Tolerance>中
    //! 警告：如果投影失败，此方法将返回空句柄
    Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Standard_Real First, const Standard_Real Last, const Handle(Geom_Surface)& S, const Standard_Real UFirst, const Standard_Real ULast, const Standard_Real VFirst, const Standard_Real VLast, Standard_Real& Tolerance);

  //! 计算3D曲线在曲面上的2D参数曲线
  //! (使用GeomProjLib_ProjectedCurve类)
  //! 3D曲线在参数范围[First, Last]内进行处理
  //! <Tolerance>作为输入参数，用于投影需要近似计算的情况
  //! 在这种情况下，实际达到的精度会作为输出值设置到<Tolerance>中
  //! 警告：如果投影失败，此方法将返回空句柄
  Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Standard_Real First, const Standard_Real Last, const Handle(Geom_Surface)& S, Standard_Real& Tolerance);

  //! 计算3D曲线在曲面上的2D参数曲线
  //! (使用GeomProjLib_ProjectedCurve类)
  //! 3D曲线在参数范围[First, Last]内进行处理
  //! 如果投影需要近似计算，将使用Precision::PApproximation()作为精度
  //! 警告：如果投影失败，此方法将返回空句柄
  Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Standard_Real First, const Standard_Real Last, const Handle(Geom_Surface)& S);

  //! 计算3D曲线在曲面上的2D参数曲线
  //! (使用GeomProjLib_ProjectedCurve类)
  //! 如果投影需要近似计算，将使用Precision::PApproximation()作为精度
  //! 警告：如果投影失败，此方法将返回空句柄
  Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S);

  //! 计算3D曲线在曲面上的2D参数曲线
  //! (使用GeomProjLib_ProjectedCurve类)
  //! 如果投影需要近似计算，将使用Precision::PApproximation()作为精度
  //! 警告：如果投影失败，此方法将返回空句柄
  //! 可以稍微扩展曲面的边界范围
  Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S, const Standard_Real UDeb, const Standard_Real UFin, const Standard_Real VDeb, const Standard_Real VFin);

  //! 计算3D曲线在曲面上的2D参数曲线
  //! (使用GeomProjLib_ProjectedCurve类)
  //! 如果投影需要近似计算，将使用Precision::PApproximation()作为精度
  //! 警告：如果投影失败，此方法将返回空句柄
  //! 可以稍微扩展曲面的边界范围
  Standard_EXPORT static Handle(Geom2d_Curve) Curve2d(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S, const Standard_Real UDeb, const Standard_Real UFin, const Standard_Real VDeb, const Standard_Real VFin, Standard_Real& Tolerance);

  //! 计算3D曲线在曲面上的法向投影，得到新的3D曲线
  //! 警告：如果投影失败，返回空句柄
  Standard_EXPORT static Handle(Geom_Curve) Project(const Handle(Geom_Curve)& C, const Handle(Geom_Surface)& S);

  //! 计算3D曲线在平面上沿指定方向的投影，得到新的3D曲线
  //! 如果<KeepParametrization>为true，投影曲线<PC>的参数化将与原始曲线<C>相同
  //! 即：对于每个u，proj(C(u)) = PC(u)
  //! 否则，参数化可能会改变
  Standard_EXPORT static Handle(Geom_Curve) ProjectOnPlane(const Handle(Geom_Curve)& Curve, const Handle(Geom_Plane)& Plane, const gp_Dir& Dir, const Standard_Boolean KeepParametrization);

protected:

private:
};

#endif // _GeomProjLib_HeaderFile