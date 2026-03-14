#ifndef _Bnd_Box_HeaderFile
#define _Bnd_Box_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <gp_Pnt.hxx>
#include <Standard_Real.hxx>
#include <Standard_Boolean.hxx>

class gp_Pnt;
class gp_Dir;
class gp_Trsf;
class gp_Lin;
class gp_Pln;

//! 描述三维空间中的包围盒
//! 包围盒与坐标系轴平行。若为有限盒，由以下三个区间定义：
//! - [Xmin, Xmax]
//! - [Ymin, Ymax]
//! - [Zmin, Zmax]
//! 包围盒可在一个或多个方向上无限（即开放），状态包括：
//! - OpenXmin：X轴负方向无限
//! - OpenXmax：X轴正方向无限
//! - OpenYmin：Y轴负方向无限
//! - OpenYmax：Y轴正方向无限
//! - OpenZmin：Z轴负方向无限
//! - OpenZmax：Z轴正方向无限
//! - WholeSpace：所有方向均无限（任意点均在盒内）
//! - Void：空盒（无任何点在盒内）
//! 包围盒由以下成员定义：
//! - 六个边界（Xmin, Xmax, Ymin, Ymax, Zmin, Zmax）：限定有限盒的范围
//! - 八个标志位（OpenXmin, OpenXmax, OpenYmin, OpenYmax, OpenZmin, OpenZmax, WholeSpace, Void）：描述无限或空盒状态
//! - 间隙（Gap）：在查询有限边界时，各方向两侧均包含该间隙值
class Bnd_Box {
public:

  DEFINE_STANDARD_ALLOC // 标准内存分配宏

    //! 创建空盒（状态为Void，间隙为0）
    Standard_EXPORT Bnd_Box();

  //! 通过最小/最大角点创建包围盒（状态为Void，间隙为0）
  Standard_EXPORT Bnd_Box(const gp_Pnt& theMin, const gp_Pnt& theMax);

  //! 设置为全空间盒（所有方向无限）
  void SetWhole() { Flags = WholeMask; }

  //! 设置为空盒（所有点均在盒外）
  void SetVoid() {
    Xmin = RealLast();   // 最大实数（表示正无穷）
    Xmax = -RealLast();  // 最小实数（表示负无穷）
    Ymin = RealLast();
    Ymax = -RealLast();
    Zmin = RealLast();
    Zmax = -RealLast();
    Flags = VoidMask;
    Gap = 0.0;
  }

  //! 设置包围盒包含点P（先清空盒，再添加点P）
  Standard_EXPORT void Set(const gp_Pnt& P);

  //! 设置包围盒包含由点P和方向D定义的射线（先清空盒，再添加射线）
  Standard_EXPORT void Set(const gp_Pnt& P, const gp_Dir& D);

  //! 扩展包围盒，使其至少包含指定的三维区间
  Standard_EXPORT void Update(const Standard_Real aXmin, const Standard_Real aYmin, const Standard_Real aZmin,
    const Standard_Real aXmax, const Standard_Real aYmax, const Standard_Real aZmax);

  //! 向包围盒中添加坐标点(X,Y,Z)
  Standard_EXPORT void Update(const Standard_Real X, const Standard_Real Y, const Standard_Real Z);

  //! 返回包围盒的间隙值
  Standard_EXPORT Standard_Real GetGap() const;

  //! 设置包围盒的间隙为绝对值Tol
  Standard_EXPORT void SetGap(const Standard_Real Tol);

  //! 按容差值扩展包围盒（有限边界：min -= |Tol|，max += |Tol|）
  Standard_EXPORT void Enlarge(const Standard_Real Tol);

  //! 返回包含间隙的包围盒边界（若无限，返回±Precision::Infinite()；空盒抛出异常）
  Standard_EXPORT void Get(Standard_Real& theXmin, Standard_Real& theYmin, Standard_Real& theZmin,
    Standard_Real& theXmax, Standard_Real& theYmax, Standard_Real& theZmax) const;

  //! 返回包含间隙的最小角点（空盒抛出异常）
  Standard_EXPORT gp_Pnt CornerMin() const;

  //! 返回包含间隙的最大角点（空盒抛出异常）
  Standard_EXPORT gp_Pnt CornerMax() const;

  //! 设置X轴负方向无限
  void OpenXmin() { Flags |= XminMask; }

  //! 设置X轴正方向无限
  void OpenXmax() { Flags |= XmaxMask; }

  //! 设置Y轴负方向无限
  void OpenYmin() { Flags |= YminMask; }

  //! 设置Y轴正方向无限
  void OpenYmax() { Flags |= YmaxMask; }

  //! 设置Z轴负方向无限
  void OpenZmin() { Flags |= ZminMask; }

  //! 设置Z轴正方向无限
  void OpenZmax() { Flags |= ZmaxMask; }

  //! 是否存在至少一个开放方向
  Standard_Boolean IsOpen() const { return (Flags & WholeMask) != 0; }

  //! X轴负方向是否开放
  Standard_Boolean IsOpenXmin() const { return (Flags & XminMask) != 0; }

  //! X轴正方向是否开放
  Standard_Boolean IsOpenXmax() const { return (Flags & XmaxMask) != 0; }

  //! Y轴负方向是否开放（注：原文Ymix应为Ymin）
  Standard_Boolean IsOpenYmin() const { return (Flags & YminMask) != 0; }

  //! Y轴正方向是否开放
  Standard_Boolean IsOpenYmax() const { return (Flags & YmaxMask) != 0; }

  //! Z轴负方向是否开放
  Standard_Boolean IsOpenZmin() const { return (Flags & ZminMask) != 0; }

  //! Z轴正方向是否开放
  Standard_Boolean IsOpenZmax() const { return (Flags & ZmaxMask) != 0; }

  //! 是否为全空间盒（所有方向无限）
  Standard_Boolean IsWhole()    const { return (Flags & WholeMask) == WholeMask; }

  //! 是否为空盒
  Standard_Boolean IsVoid()     const { return (Flags & VoidMask) != 0; }

  //! X轴区间宽度是否小于容差（xmax - xmin < tol）
  Standard_EXPORT Standard_Boolean IsXThin(const Standard_Real tol) const;

  //! Y轴区间宽度是否小于容差
  Standard_EXPORT Standard_Boolean IsYThin(const Standard_Real tol) const;

  //! Z轴区间宽度是否小于容差
  Standard_EXPORT Standard_Boolean IsZThin(const Standard_Real tol) const;

  //! 三个轴是否均小于容差（即包围盒在三维均“纤细”）
  Standard_EXPORT Standard_Boolean IsThin(const Standard_Real tol) const;

  //! 返回应用变换T后的包围盒（警告：几何变换可能增大包围盒尺寸，非优化操作）
  Standard_NODISCARD Standard_EXPORT Bnd_Box Transformed(const gp_Trsf& T) const;

  //! 将另一个包围盒合并到当前盒
  Standard_EXPORT void Add(const Bnd_Box& Other);

  //! 向包围盒中添加点P
  Standard_EXPORT void Add(const gp_Pnt& P);

  //! 沿方向D从点P扩展包围盒
  Standard_EXPORT void Add(const gp_Pnt& P, const gp_Dir& D);

  //! 沿指定方向扩展包围盒（可能变为1/2/3个方向无限的盒）
  Standard_EXPORT void Add(const gp_Dir& D);

  //! 点P是否在盒外
  Standard_EXPORT Standard_Boolean IsOut(const gp_Pnt& P) const;

  //! 直线L是否与盒不相交
  Standard_EXPORT Standard_Boolean IsOut(const gp_Lin& L) const;

  //! 平面P是否与盒不相交
  Standard_EXPORT Standard_Boolean IsOut(const gp_Pln& P) const;

  //! 另一个包围盒Other是否与当前盒不相交或在外部
  Standard_EXPORT Standard_Boolean IsOut(const Bnd_Box& Other) const;

  //! 变换后的包围盒Other是否与当前盒不相交或在外部
  Standard_EXPORT Standard_Boolean IsOut(const Bnd_Box& Other, const gp_Trsf& T) const;

  //! 变换后的当前盒与变换后的Other盒是否不相交或在外部
  Standard_EXPORT Standard_Boolean IsOut(const gp_Trsf& T1, const Bnd_Box& Other, const gp_Trsf& T2) const;

  //! 由点P1、P2和方向D定义的平行带是否与盒不相交
  Standard_EXPORT Standard_Boolean IsOut(const gp_Pnt& P1, const gp_Pnt& P2, const gp_Dir& D) const;

  //! 计算两包围盒的最小距离
  Standard_EXPORT Standard_Real Distance(const Bnd_Box& Other) const;

  //! 输出包围盒内容（调试用）
  Standard_EXPORT void Dump() const;

  //! 计算包围盒的对角线平方（空盒返回0）
  Standard_Real SquareExtent() const {
    if (IsVoid()) {
      return 0.0;
    }
    const Standard_Real aDx = Xmax - Xmin + Gap + Gap; // 包含两侧间隙
    const Standard_Real aDy = Ymax - Ymin + Gap + Gap;
    const Standard_Real aDz = Zmax - Zmin + Gap + Gap;
    return aDx * aDx + aDy * aDy + aDz * aDz;
  }

  //! 返回无限盒的有限部分（若本身有限则返回自身；若无限且无有限点则返回空盒）
  Bnd_Box FinitePart() const {
    if (!HasFinitePart()) {
      return Bnd_Box();
    }
    Bnd_Box aBox;
    aBox.Update(Xmin, Ymin, Zmin, Xmax, Ymax, Zmax); // 更新有限边界
    aBox.SetGap(Gap); // 复制间隙
    return aBox;
  }

  //! 是否存在有限部分（非空且Xmax >= Xmin）
  Standard_Boolean HasFinitePart() const {
    return !IsVoid() && Xmax >= Xmin;
  }

  //! 将包围盒内容序列化为JSON流（调试用）
  Standard_EXPORT void DumpJson(Standard_OStream& theOStream, Standard_Integer theDepth = -1) const;

  //! 从JSON流反序列化包围盒内容
  Standard_EXPORT Standard_Boolean InitFromJson(const Standard_SStream& theSStream, Standard_Integer& theStreamPos);

protected:

  //! 标志位枚举（位掩码）
  enum MaskFlags {
    VoidMask = 0x01,  // 空盒标志
    XminMask = 0x02,  // X负方向无限
    XmaxMask = 0x04,  // X正方向无限
    YminMask = 0x08,  // Y负方向无限
    YmaxMask = 0x10,  // Y正方向无限
    ZminMask = 0x20,  // Z负方向无限
    ZmaxMask = 0x40,  // Z正方向无限
    WholeMask = 0x7e   // 全空间标志（除Void外的所有开放标志组合）
  };

private:
  Standard_Real Xmin;  // X轴最小坐标
  Standard_Real Xmax;  // X轴最大坐标
  Standard_Real Ymin;  // Y轴最小坐标
  Standard_Real Ymax;  // Y轴最大坐标
  Standard_Real Zmin;  // Z轴最小坐标
  Standard_Real Zmax;  // Z轴最大坐标
  Standard_Real Gap;   // 边界间隙
  Standard_Integer Flags; // 状态标志位（按位掩码存储）
};

#endif // _Bnd_Box_HeaderFile