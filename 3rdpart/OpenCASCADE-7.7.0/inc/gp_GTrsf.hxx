#ifndef _gp_GTrsf_HeaderFile
#define _gp_GTrsf_HeaderFile

#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <gp_Mat.hxx>
#include <gp_Trsf.hxx>
#include <gp_TrsfForm.hxx>
#include <gp_XYZ.hxx>
#include <Standard_ConstructionError.hxx>
#include <Standard_OutOfRange.hxx>

// 避免与 windows.h 中定义的 SetForm 宏发生冲突
#ifdef SetForm
#undef SetForm
#endif

//! 定义三维空间中的非持久变换。
//! 此变换是一种通用变换。
//! 它可以是 gp_Trsf 变换、仿射变换，或者你可以通过给出变换矩阵来定义自己的变换。
//!
//! 使用 gp_GTrsf 只能变换坐标三元组 gp_XYZ。
//! 不能变换其他几何对象，因为这些变换可能会改变非基本几何对象的性质。
//! gp_GTrsf 变换可以表示如下：
//! @code
//!    V1   V2   V3    T       XYZ        XYZ
//! | a11  a12  a13   a14 |   | x |      | x'|
//! | a21  a22  a23   a24 |   | y |      | y'|
//! | a31  a32  a33   a34 |   | z |   =  | z'|
//! |  0    0    0     1  |   | 1 |      | 1 |
//! @endcode
//! 其中 {V1, V2, V3} 定义了变换的向量部分，T 定义了变换的平移部分。
//! 警告
//! gp_GTrsf 变换仅适用于坐标。
//! 如果你将此类变换应用于几何对象的所有点，请小心，因为这可能会改变对象的性质，从而使其变得不一致！
//! 通常，仿射变换会将圆变换为椭圆。
//! 为避免修改对象的性质，请使用 gp_Trsf 变换，因为此类对象能保持几何对象的性质。
class gp_GTrsf {
public:

  DEFINE_STANDARD_ALLOC

    //! 返回恒等变换。
    gp_GTrsf() {
    shape = gp_Identity;
    matrix.SetScale(1.0);
    loc.SetCoord(0.0, 0.0, 0.0);
    scale = 1.0;
  }

  //! 将 gp_Trsf 变换 theT 转换为通用变换，即返回一个与 Trsf theT 具有相同系数矩阵的 GTrsf。
  gp_GTrsf(const gp_Trsf& theT) {
    shape = theT.Form();
    matrix = theT.matrix;
    loc = theT.TranslationPart();
    scale = theT.ScaleFactor();
  }

  //! 根据矩阵 theM 和向量 theV 创建一个变换，其中 theM 定义了变换的向量部分，V 定义了平移部分。
  gp_GTrsf(const gp_Mat& theM, const gp_XYZ& theV)
    : matrix(theM),
    loc(theV) {
    shape = gp_Other;
    scale = 0.0;
  }

  //! 将此变换更改为相对于轴 theA1 、比例为 theRatio 的仿射变换。
  //! 注意：仿射变换是一种逐点变换，它将任意点 P 变换为点 P'，使得如果 H 是点 P 在轴 theA1 或平面 A2 上的正交投影，则向量 HP 和 HP' 满足：
  //! HP' = theRatio * HP。
  void SetAffinity(const gp_Ax1& theA1, const Standard_Real theRatio);

  //! 将此变换更改为相对于由坐标系 theA2 的原点、“X 方向”和“Y 方向”定义的平面、比例为 theRatio 的仿射变换。
  //! 注意：仿射变换是一种逐点变换，它将任意点 P 变换为点 P'，使得如果 H 是点 P 在轴 A1 或平面 theA2 上的正交投影，则向量 HP 和 HP' 满足：
  //! HP' = theRatio * HP。
  void SetAffinity(const gp_Ax2& theA2, const Standard_Real theRatio);

  //! 用 theValue 替换表示此变换的矩阵的系数 (theRow, theCol)。
  //! 如果 theRow < 1 或 theRow > 3 或 theCol < 1 或 theCol > 4，则抛出 OutOfRange 异常。
  void SetValue(const Standard_Integer theRow, const Standard_Integer theCol, const Standard_Real theValue);

  //! 用 theMatrix 替换此变换的向量部分。
  void SetVectorialPart(const gp_Mat& theMatrix) {
    matrix = theMatrix;
    shape = gp_Other;
    scale = 0.0;
  }

  //! 用数字三元组 theCoord 的坐标替换此变换的平移部分。
  Standard_EXPORT void SetTranslationPart(const gp_XYZ& theCoord);

  //! 将 theT 的向量部分和平移部分赋值给此变换。
  void SetTrsf(const gp_Trsf& theT) {
    shape = theT.shape;
    matrix = theT.matrix;
    loc = theT.loc;
    scale = theT.scale;
  }

  //! 如果此变换的向量部分的行列式为负，则返回 true。
  Standard_Boolean IsNegative() const { return matrix.Determinant() < 0.0; }

  //! 如果此变换是奇异的（因此无法求逆），则返回 true。
  //! 注意：使用高斯 LU 分解来求变换矩阵的逆。因此，如果找到的最大主元小于或等于 gp::Resolution()，则认为该变换是奇异的。
  //! 警告
  //! 如果此变换是奇异的，则无法求逆。
  Standard_Boolean IsSingular() const { return matrix.IsSingular(); }

  //! 返回变换的类型。它可以是恒等变换、旋转变换、平移变换、镜像变换（相对于点、轴或平面）、缩放变换、复合变换或其他类型的变换。
  gp_TrsfForm Form() const { return shape; }

  //! 验证并设置 GTrsf 的类型为 Other 或 CompoundTrsf
  //! 示例：
  //! @code
  //! myGTrsf.SetValue(row1,col1,val1);
  //! myGTrsf.SetValue(row2,col2,val2);
  //! ...
  //! myGTrsf.SetForm();
  //! @endcode
  Standard_EXPORT void SetForm();

  //! 返回 GTrsf 的平移部分。
  const gp_XYZ& TranslationPart() const { return loc; }

  //! 计算 GTrsf 的向量部分。返回的矩阵是一个 3*3 的矩阵。
  const gp_Mat& VectorialPart() const { return matrix; }

  //! 返回全局变换矩阵的系数。
  //! 如果 theRow < 1 或 theRow > 3 或 theCol < 1 或 theCol > 4，则抛出 OutOfRange 异常。
  Standard_Real Value(const Standard_Integer theRow, const Standard_Integer theCol) const;

  Standard_Real operator() (const Standard_Integer theRow, const Standard_Integer theCol) const { return Value(theRow, theCol); }

  Standard_EXPORT void Invert();

  //! 计算逆变换。
  //! 如果变换矩阵不可逆，则抛出异常。
  Standard_NODISCARD gp_GTrsf Inverted() const {
    gp_GTrsf aT = *this;
    aT.Invert();
    return aT;
  }

  //! 计算由 theT 和 <me> 组合而成的变换。
  //! 在 C++ 实现中，你也可以写成 Tcomposed = <me> * theT。
  //! 示例：
  //! @code
  //! gp_GTrsf T1, T2, Tcomp; ...............
  //! // 组合变换
  //! Tcomp = T2.Multiplied(T1);         // 或者 (Tcomp = T2 * T1)
  //! // 点的变换
  //! gp_XYZ P(10.,3.,4.);
  //! gp_XYZ P1(P);
  //! Tcomp.Transforms(P1);               // 使用 Tcomp
  //! gp_XYZ P2(P);
  //! T1.Transforms(P2);                  // 使用 T1 然后 T2
  //! T2.Transforms(P2);                  // P1 = P2 !!!
  //! @endcode
  Standard_NODISCARD gp_GTrsf Multiplied(const gp_GTrsf& theT) const {
    gp_GTrsf aTres = *this;
    aTres.Multiply(theT);
    return aTres;
  }

  Standard_NODISCARD gp_GTrsf operator * (const gp_GTrsf& theT)  const { return Multiplied(theT); }

  //! 计算 <me> 和 theT 组合而成的变换。
  //! <me> = <me> * theT
  Standard_EXPORT void Multiply(const gp_GTrsf& theT);

  void operator *= (const gp_GTrsf& theT) { Multiply(theT); }

  //! 计算变换 theT 和此变换的乘积，并将结果赋值给此变换。
  //! this = theT * this
  Standard_EXPORT void PreMultiply(const gp_GTrsf& theT);

  Standard_EXPORT void Power(const Standard_Integer theN);

  //! 计算：
  //! - 如果 theN 为正，则为此变换自身相乘 theN 次的乘积；
  //! - 如果 theN 为负，则为此变换的逆变换自身相乘 |theN| 次的乘积。
  //! 如果 theN 等于零，则结果等于恒等变换。
  //! 即：<me> * <me> * .......* <me>，共 theN 次。
  //! 如果 theN = 0，则 <me> = 恒等变换
  //! 如果 theN < 0，则 <me> = <me>.Inverse() *...........* <me>.Inverse()。
  //!
  //! 如果 N < 0 且变换矩阵不可逆，则抛出异常。
  Standard_NODISCARD gp_GTrsf Powered(const Standard_Integer theN) const {
    gp_GTrsf aT = *this;
    aT.Power(theN);
    return aT;
  }

  //! 用 GTrsf 变换一个三元组 XYZ。
  void Transforms(gp_XYZ& theCoord) const;

  //! 用 GTrsf 变换坐标 (theX, theY, theZ)。
  void Transforms(Standard_Real& theX, Standard_Real& theY, Standard_Real& theZ) const;

  //! 将 GTrsf 转换为 gp_Trsf。
  gp_Trsf Trsf() const;

  //! 将变换转换为 4x4 矩阵。
  template<class T>
  void GetMat4(NCollection_Mat4<T>& theMat) const {
    if (shape == gp_Identity) {
      theMat.InitIdentity();
      return;
    }

    theMat.SetValue(0, 0, static_cast<T> (Value(1, 1)));
    theMat.SetValue(0, 1, static_cast<T> (Value(1, 2)));
    theMat.SetValue(0, 2, static_cast<T> (Value(1, 3)));
    theMat.SetValue(0, 3, static_cast<T> (Value(1, 4)));
    theMat.SetValue(1, 0, static_cast<T> (Value(2, 1)));
    theMat.SetValue(1, 1, static_cast<T> (Value(2, 2)));
    theMat.SetValue(1, 2, static_cast<T> (Value(2, 3)));
    theMat.SetValue(1, 3, static_cast<T> (Value(2, 4)));
    theMat.SetValue(2, 0, static_cast<T> (Value(3, 1)));
    theMat.SetValue(2, 1, static_cast<T> (Value(3, 2)));
    theMat.SetValue(2, 2, static_cast<T> (Value(3, 3)));
    theMat.SetValue(2, 3, static_cast<T> (Value(3, 4)));
    theMat.SetValue(3, 0, static_cast<T> (0));
    theMat.SetValue(3, 1, static_cast<T> (0));
    theMat.SetValue(3, 2, static_cast<T> (0));
    theMat.SetValue(3, 3, static_cast<T> (1));
  }
  //! Convert transformation from 4x4 matrix.
  template<class T>
  void SetMat4 (const NCollection_Mat4<T>& theMat)
  {
    shape = gp_Other;
    scale = 0.0;
    matrix.SetValue (1, 1, theMat.GetValue (0, 0));
    matrix.SetValue (1, 2, theMat.GetValue (0, 1));
    matrix.SetValue (1, 3, theMat.GetValue (0, 2));
    matrix.SetValue (2, 1, theMat.GetValue (1, 0));
    matrix.SetValue (2, 2, theMat.GetValue (1, 1));
    matrix.SetValue (2, 3, theMat.GetValue (1, 2));
    matrix.SetValue (3, 1, theMat.GetValue (2, 0));
    matrix.SetValue (3, 2, theMat.GetValue (2, 1));
    matrix.SetValue (3, 3, theMat.GetValue (2, 2));
    loc.SetCoord (theMat.GetValue (0, 3), theMat.GetValue (1, 3), theMat.GetValue (2, 3));
  }

  //! Dumps the content of me into the stream
  Standard_EXPORT void DumpJson (Standard_OStream& theOStream, Standard_Integer theDepth = -1) const;

private:

  gp_Mat matrix;
  gp_XYZ loc;
  gp_TrsfForm shape;
  Standard_Real scale;

};


//=======================================================================
//function : SetAffinity
// purpose :
//=======================================================================
inline void gp_GTrsf::SetAffinity (const gp_Ax1& theA1, const Standard_Real theRatio)
{
  shape = gp_Other;
  scale = 0.0;
  matrix.SetDot (theA1.Direction().XYZ());
  matrix.Multiply (1.0 - theRatio);
  matrix.SetDiagonal (matrix.Value (1,1) + theRatio,
                      matrix.Value (2,2) + theRatio,
                      matrix.Value (3,3) + theRatio);
  loc = theA1.Location().XYZ();
  loc.Reverse ();
  loc.Multiply (matrix);
  loc.Add (theA1.Location().XYZ());
}

//=======================================================================
//function : SetAffinity
// purpose :
//=======================================================================
inline void gp_GTrsf::SetAffinity (const gp_Ax2& theA2, const Standard_Real theRatio)
{
  shape = gp_Other;
  scale = 0.0;
  matrix.SetDot (theA2.Direction().XYZ());
  matrix.Multiply (theRatio - 1.);
  loc = theA2.Location().XYZ();
  loc.Reverse ();
  loc.Multiply (matrix);
  matrix.SetDiagonal (matrix.Value (1,1) + 1.,
                      matrix.Value (2,2) + 1.,
                      matrix.Value (3,3) + 1.);
}

//=======================================================================
//function : SetValue
// purpose :
//=======================================================================
inline void gp_GTrsf::SetValue (const Standard_Integer theRow,
                                const Standard_Integer theCol,
                                const Standard_Real theValue)
{
  Standard_OutOfRange_Raise_if
    (theRow < 1 || theRow > 3 || theCol < 1 || theCol > 4, " ");
  if (theCol == 4)
  {
    loc.SetCoord (theRow, theValue);
    if (shape == gp_Identity)
    {
      shape = gp_Translation;
    }
    return;
  }
  else
  {
    if (!(shape == gp_Other) && !(scale == 1.0))
    {
      matrix.Multiply (scale);
    }
    matrix.SetValue (theRow, theCol, theValue);
    shape = gp_Other;
    scale = 0.0;
    return;
  }
}

//=======================================================================
//function : Value
// purpose :
//=======================================================================
inline Standard_Real gp_GTrsf::Value (const Standard_Integer theRow,
                                      const Standard_Integer theCol) const
{
  Standard_OutOfRange_Raise_if
    (theRow < 1 || theRow > 3 || theCol < 1 || theCol > 4, " ");
  if (theCol == 4)
  {
    return loc.Coord (theRow);
  }
  if (shape == gp_Other)
  {
    return matrix.Value (theRow, theCol);
  }
  return scale * matrix.Value (theRow, theCol);
}

//=======================================================================
//function : Transforms
// purpose :
//=======================================================================
inline void gp_GTrsf::Transforms (gp_XYZ& theCoord) const
{
  theCoord.Multiply (matrix);
  if (!(shape == gp_Other) && !(scale == 1.0))
  {
    theCoord.Multiply (scale);
  }
  theCoord.Add (loc);
}

//=======================================================================
//function : Transforms
// purpose :
//=======================================================================
inline void gp_GTrsf::Transforms (Standard_Real& theX, Standard_Real& theY, Standard_Real& theZ) const
{
  gp_XYZ aTriplet (theX, theY, theZ);
  aTriplet.Multiply (matrix);
  if (!(shape == gp_Other) && !(scale == 1.0))
  {
    aTriplet.Multiply (scale);
  }
  aTriplet.Add (loc);
  aTriplet.Coord (theX, theY, theZ);
}

//=======================================================================
//function : Trsf
// purpose :
//=======================================================================
inline gp_Trsf gp_GTrsf::Trsf() const
{
  if (Form() == gp_Other)
  {
    throw Standard_ConstructionError("gp_GTrsf::Trsf() - non-orthogonal GTrsf");
  }
  gp_Trsf aT;
  aT.shape = shape;
  aT.scale = scale;
  aT.matrix = matrix;
  aT.loc = loc;
  return aT;
}

#endif // _gp_GTrsf_HeaderFile
