// 创建时间：1997年8月26日
// 创建人：Stepan MISHIN
// 版权所有 (c) 1997 - 1999 Matra Datavision
// 版权所有 (c) 1999 - 2014 OPEN CASCADE SAS
//
// 本文件是Open CASCADE技术软件库的一部分。
//
// 此库为自由软件；你可以根据自由软件基金会发布的GNU较宽松通用公共许可证（LGPL）第2.1版的条款对其进行重新分发和修改，该许可证在文件OCCT_LGPL_EXCEPTION.txt中有特殊定义。请查阅包含在OCCT发行版中的文件LICENSE_LGPL_21.txt，以获取完整的许可证文本和免责声明。
//
// 或者，本文件也可根据Open CASCADE商业许可证或合同协议使用。

#ifndef _GeomConvert_ApproxSurface_HeaderFile
#define _GeomConvert_ApproxSurface_HeaderFile

#include <Adaptor3d_Surface.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_OStream.hxx>

class Geom_BSplineSurface;
class Geom_Surface;

//! 一个用于将曲面转换为B样条曲面的框架。通过在给定的公差范围内进行逼近，将曲面转换为B样条曲面。
class GeomConvert_ApproxSurface {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造一个曲面逼近框架，其定义如下：
    //! - 圆锥曲面Surf
    //! - 公差值Tol3d
    //! - U和V参数方向上的连续性程度UContinuity和VContinuity
    //! - 定义B样条曲线的多项式在U和V参数方向上可能具有的最高次数MaxDegU和MaxDegV
    //! - 生成的B样条曲线允许的最大段数MaxSegments
    //! - 精度索引PrecisCode
    Standard_EXPORT GeomConvert_ApproxSurface(const Handle(Geom_Surface)& Surf, const Standard_Real Tol3d, 
      const GeomAbs_Shape UContinuity, const GeomAbs_Shape VContinuity,
      const Standard_Integer MaxDegU, const Standard_Integer MaxDegV, 
      const Standard_Integer MaxSegments, const Standard_Integer PrecisCode);

  //! 构造一个曲面逼近框架，其定义如下：
  //! - 曲面Surf
  //! - 公差值Tol3d
  //! - U和V参数方向上的连续性程度UContinuity和VContinuity
  //! - 定义B样条曲线的多项式在U和V参数方向上可能具有的最高次数MaxDegU和MaxDegV
  //! - 生成的B样条曲线允许的最大段数MaxSegments
  //! - 精度索引PrecisCode
  Standard_EXPORT GeomConvert_ApproxSurface(const Handle(Adaptor3d_Surface)& Surf, const Standard_Real Tol3d, 
    const GeomAbs_Shape UContinuity, const GeomAbs_Shape VContinuity,
    const Standard_Integer MaxDegU, const Standard_Integer MaxDegV, 
    const Standard_Integer MaxSegments, const Standard_Integer PrecisCode);

  //! 返回逼近算法得到的B样条曲面。
  Standard_EXPORT Handle(Geom_BSplineSurface) Surface() const;

  //! 如果逼近操作已完成，则返回Standard_True。
  Standard_EXPORT Standard_Boolean IsDone() const;

  //! 如果逼近操作得到的结果不一定在所需公差范围内，或者得到的结果未达到期望的连续性，则返回true。
  Standard_EXPORT Standard_Boolean HasResult() const;

  //! 返回源圆锥曲面与逼近得到的B样条曲面之间的最大距离（逼近完成时>0，未进行逼近时为0）。
  Standard_EXPORT Standard_Real MaxError() const;

  //! 在流o上打印关于对象当前状态的信息。
  Standard_EXPORT void Dump(Standard_OStream& o) const;

protected:

private:

  //! 将曲面转换为B样条曲面
  Standard_EXPORT void Approximate(const Handle(Adaptor3d_Surface)& theSurf, const Standard_Real theTol3d, const GeomAbs_Shape theUContinuity, const GeomAbs_Shape theVContinuity, const Standard_Integer theMaxDegU, const Standard_Integer theMaxDegV, const Standard_Integer theMaxSegments, const Standard_Integer thePrecisCode);

  Standard_Boolean myIsDone;
  Standard_Boolean myHasResult;
  Handle(Geom_BSplineSurface) myBSplSurf;
  Standard_Real myMaxError;

};

#endif // _GeomConvert_ApproxSurface_HeaderFile