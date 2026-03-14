#ifndef _gp_Lin_HeaderFile
#define _gp_Lin_HeaderFile

#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>
#include <gp_Vec.hxx>

//! 描述三维空间中的一条直线。
//! 一条直线在空间中的位置由一个轴（一个 gp_Ax1 对象）确定，该轴给出了直线的原点和单位向量。
//! 一条直线和一个轴是类似的对象，因此，我们可以将它们相互转换。一条直线提供了对其定位轴上大多数编辑和查询函数的直接访问。
//! 此外，直线还具有用于计算距离和位置的特定函数。
//! 另请参阅
//! gce_MakeLin，它提供了用于更复杂直线构造的函数
//! Geom_Line，它提供了用于构造直线的额外函数，并且特别适用于直线的参数方程
class gp_Lin {
public:

  // 定义标准内存分配宏
  DEFINE_STANDARD_ALLOC

    //! 创建一条与参考坐标系的 Z 轴对应的直线。
    gp_Lin() {}

  //! 根据轴 theA1 创建一条直线。
  gp_Lin(const gp_Ax1& theA1)
    : pos(theA1) {
  }

  //! 创建一条通过点 theP 且与向量 theV 平行的直线（theP 和 theV 分别是直线定位轴的原点和单位向量）。
  gp_Lin(const gp_Pnt& theP, const gp_Dir& theV)
    : pos(theP, theV) {
  }

  // 反转直线的方向
  void Reverse() {
    pos.Reverse();
  }

  //! 反转直线的方向。
  //! 注意：
  //! - Reverse 会将结果赋给这条直线，而
  //! - Reversed 会创建一条新的直线。
  // 返回反转方向后的直线
  Standard_NODISCARD gp_Lin Reversed() const {
    gp_Lin aL = *this;
    aL.pos.Reverse();
    return aL;
  }

  //! 更改直线的方向。
  void SetDirection(const gp_Dir& theV) { pos.SetDirection(theV); }

  //! 更改直线的位置点（原点）。
  void SetLocation(const gp_Pnt& theP) { pos.SetLocation(theP); }

  //! 完全重新定义直线。
  //! <theA1> 的“位置”点是直线的原点。
  //! <theA1> 的“方向”是直线的方向。
  void SetPosition(const gp_Ax1& theA1) { pos = theA1; }

  //! 返回直线的方向。
  const gp_Dir& Direction() const { return pos.Direction(); }

  //! 返回直线的位置点（原点）。
  const gp_Pnt& Location() const { return pos.Location(); }

  //! 返回与 <me> 具有相同位置和方向的轴放置（一个轴）。
  const gp_Ax1& Position() const { return pos; }

  //! 计算两条直线之间的夹角（以弧度为单位）。
  Standard_Real Angle(const gp_Lin& theOther) const {
    return pos.Direction().Angle(theOther.pos.Direction());
  }

  //! 如果这条直线包含点 theP，即点 theP 与这条直线之间的距离小于或等于 theLinearTolerance，则返回 true。
  Standard_Boolean Contains(const gp_Pnt& theP, const Standard_Real theLinearTolerance) const {
    return Distance(theP) <= theLinearTolerance;
  }

  //! 计算 <me> 与点 theP 之间的距离。
  Standard_Real Distance(const gp_Pnt& theP) const;

  //! 计算两条直线之间的距离。
  Standard_EXPORT Standard_Real Distance(const gp_Lin& theOther) const;

  //! 计算 <me> 与点 theP 之间的距离的平方。
  Standard_Real SquareDistance(const gp_Pnt& theP) const;

  //! 计算两条直线之间的距离的平方。
  Standard_Real SquareDistance(const gp_Lin& theOther) const {
    Standard_Real aD = Distance(theOther);
    return aD * aD;
  }

  //! 计算垂直于 <me> 的方向且通过点 theP 的直线。
  //! 如果 <me> 与点 theP 之间的距离小于或等于 gp 中的 Resolution，则抛出 ConstructionError 异常，
  //! 因为在三维空间中有无数个解。
  gp_Lin Normal(const gp_Pnt& theP) const;

  Standard_EXPORT void Mirror(const gp_Pnt& theP);

  //! 相对于点 theP（该点是对称中心）执行直线的对称变换。
  Standard_NODISCARD Standard_EXPORT gp_Lin Mirrored(const gp_Pnt& theP) const;

  Standard_EXPORT void Mirror(const gp_Ax1& theA1);

  //! 相对于轴放置（该轴是对称轴）执行直线的对称变换。
  Standard_NODISCARD Standard_EXPORT gp_Lin Mirrored(const gp_Ax1& theA1) const;

  Standard_EXPORT void Mirror(const gp_Ax2& theA2);

  //! 相对于一个平面对直线执行对称变换。轴放置 <theA2> 定位了对称平面：（位置，X 方向，Y 方向）。
  Standard_NODISCARD Standard_EXPORT gp_Lin Mirrored(const gp_Ax2& theA2) const;

  // 绕轴 theA1 旋转直线，旋转角度为 theAng（以弧度为单位）
  void Rotate(const gp_Ax1& theA1, const Standard_Real theAng) { pos.Rotate(theA1, theAng); }

  //! 旋转一条直线。A1 是旋转轴。
  //! Ang 是旋转的角度值（以弧度为单位）。
  // 返回旋转后的直线
  Standard_NODISCARD gp_Lin Rotated(const gp_Ax1& theA1, const Standard_Real theAng) const {
    gp_Lin aL = *this;
    aL.pos.Rotate(theA1, theAng);
    return aL;
  }

  // 以点 theP 为中心，按比例因子 theS 缩放直线
  void Scale(const gp_Pnt& theP, const Standard_Real theS) { pos.Scale(theP, theS); }

  //! 缩放一条直线。theS 是缩放值。
  //! 直线的“位置”点（原点）会被修改。
  //! 如果缩放因子为负，则直线的“方向”会被反转。
  // 返回缩放后的直线
  Standard_NODISCARD gp_Lin Scaled(const gp_Pnt& theP, const Standard_Real theS) const {
    gp_Lin aL = *this;
    aL.pos.Scale(theP, theS);
    return aL;
  }

  // 使用变换 theT（来自 Trsf 类）变换直线
  void Transform(const gp_Trsf& theT) { pos.Transform(theT); }

  //! 使用来自 Trsf 类的变换 theT 变换一条直线。
  // 返回变换后的直线
  Standard_NODISCARD gp_Lin Transformed(const gp_Trsf& theT) const {
    gp_Lin aL = *this;
    aL.pos.Transform(theT);
    return aL;
  }

  // 沿向量 theV 的方向平移直线，平移的大小为向量的模
  void Translate(const gp_Vec& theV) { pos.Translate(theV); }

  //! 沿向量 theV 的方向平移一条直线。
  //! 平移的大小是向量的大小。
  // 返回平移后的直线
  Standard_NODISCARD gp_Lin Translated(const gp_Vec& theV) const {
    gp_Lin aL = *this;
    aL.pos.Translate(theV);
    return aL;
  }

  // 将直线从点 theP1 平移到点 theP2
  void Translate(const gp_Pnt& theP1, const gp_Pnt& theP2) { pos.Translate(theP1, theP2); }

  //! 将一条直线从点 theP1 平移到点 theP2。
  // 返回平移后的直线
  Standard_NODISCARD gp_Lin Translated(const gp_Pnt& theP1, const gp_Pnt& theP2) const {
    gp_Lin aL = *this;
    aL.pos.Translate(gp_Vec(theP1, theP2));
    return aL;
  }

private:

  // 直线的轴放置
  gp_Ax1 pos;
};

//=======================================================================
// 函数 : Distance
// 用途 : 计算直线与点之间的距离
//=======================================================================
inline Standard_Real gp_Lin::Distance(const gp_Pnt& theP) const {
  gp_XYZ aCoord = theP.XYZ();
  aCoord.Subtract((pos.Location()).XYZ());
  aCoord.Cross((pos.Direction()).XYZ());
  return aCoord.Modulus();
}

//=======================================================================
// 函数 : SquareDistance
// 用途 : 计算直线与点之间距离的平方
//=======================================================================
inline Standard_Real gp_Lin::SquareDistance(const gp_Pnt& theP) const {
  const gp_Pnt& aLoc = pos.Location();
  gp_Vec aV(theP.X() - aLoc.X(),
    theP.Y() - aLoc.Y(),
    theP.Z() - aLoc.Z());
  aV.Cross(pos.Direction());
  return aV.SquareMagnitude();
}

//=======================================================================
// 函数 : Normal
// 用途 : 计算过点且垂直于直线的直线
//=======================================================================
inline gp_Lin gp_Lin::Normal(const gp_Pnt& theP) const {
  const gp_Pnt& aLoc = pos.Location();
  gp_Dir aV(theP.X() - aLoc.X(),
    theP.Y() - aLoc.Y(),
    theP.Z() - aLoc.Z());
  aV = pos.Direction().CrossCrossed(aV, pos.Direction());
  return gp_Lin(theP, aV);
}

#endif // _gp_Lin_HeaderFile