#ifndef _TopoDS_Shape_HeaderFile
#define _TopoDS_Shape_HeaderFile

#include <Standard_Handle.hxx>
#include <TopLoc_Location.hxx>
#include <TopoDS_TShape.hxx>

// 解决与X11头文件的名称冲突
#ifdef Convex
#undef Convex
#endif

//! 描述一种形状，其具有以下特性：
//! - 引用一个底层形状，该底层形状可能被赋予位置和方向
//! - 包含底层形状的位置信息，用于表示其在局部坐标系中的放置
//! - 包含底层形状的方向信息，基于其几何特性（而非相对于其他形状的方向）
//! 注意：如果引用的底层形状包含空的形状列表，则该Shape为空。
class TopoDS_Shape {
public:

  DEFINE_STANDARD_ALLOC

    //! 创建一个空的Shape，不引用任何对象。
    TopoDS_Shape() : myOrient(TopAbs_EXTERNAL) {}

  //! 通用移动构造函数，也可接受子类（TopoDS_Shape层次结构仅声明无额外字段的伪子类）。
  template<class T2>
  TopoDS_Shape(T2&& theOther, typename std::enable_if<opencascade::std::is_base_of<TopoDS_Shape, T2>::value>::type* = 0)
    : myTShape(std::forward<T2>(theOther).myTShape),
    myLocation(std::forward<T2>(theOther).myLocation),
    myOrient(std::forward<T2>(theOther).myOrient) {}

  //! 通用移动赋值运算符。
  template<class T2>
  typename std::enable_if<opencascade::std::is_base_of<TopoDS_Shape, T2>::value, TopoDS_Shape>::type&
    operator= (T2&& theOther) {
    myTShape = std::forward<T2>(theOther).myTShape;
    myLocation = std::forward<T2>(theOther).myLocation;
    myOrient = std::forward<T2>(theOther).myOrient;
    return *this;
  }

  //! 如果此形状为空，则返回true。换句话说，它不引用任何可能被赋予位置和方向的底层形状。
  Standard_Boolean IsNull() const { return myTShape.IsNull(); }

  //! 销毁存储在此形状中的对底层形状的引用。因此，此形状变为空。
  void Nullify() {
    myTShape.Nullify();
    myLocation.Clear();
    myOrient = TopAbs_EXTERNAL;
  }

  //! 返回形状的局部坐标系。
  const TopLoc_Location& Location() const { return myLocation; }

  //! 设置形状的局部坐标系。
  void Location(const TopLoc_Location& theLoc, const Standard_Boolean theRaiseExc = Standard_True) {
    const gp_Trsf& aTrsf = theLoc.Transformation();
    if ((Abs(Abs(aTrsf.ScaleFactor()) - 1.) > TopLoc_Location::ScalePrec() || aTrsf.IsNegative()) && theRaiseExc) {
      // 异常
      throw Standard_DomainError("禁止使用带缩放变换的位置");
    }
    else {
      myLocation = theLoc;
    }
  }

  //! 返回一个与<me>相似的形状，其局部坐标系被设置为<Loc>。
  TopoDS_Shape Located(const TopLoc_Location& theLoc, const Standard_Boolean theRaiseExc = Standard_True) const {
    TopoDS_Shape aShape(*this);
    aShape.Location(theLoc, theRaiseExc);
    return aShape;
  }

  //! 返回形状的方向。
  TopAbs_Orientation Orientation() const { return myOrient; }

  //! 设置形状的方向。
  void Orientation(TopAbs_Orientation theOrient) { myOrient = theOrient; }

  //! 返回一个与<me>相似的形状，其方向被设置为<Or>。
  TopoDS_Shape Oriented(TopAbs_Orientation theOrient) const {
    TopoDS_Shape aShape(*this);
    aShape.Orientation(theOrient);
    return aShape;
  }

  //! 返回实际形状实现的句柄。
  const Handle(TopoDS_TShape)& TShape() const { return myTShape; }

  //! 返回与该形状对应的TopAbs_ShapeEnum枚举值，例如顶点（VERTEX）、边（EDGE）等。
  //! 异常
  //! 如果此形状为空，则抛出Standard_NullObject。
  TopAbs_ShapeEnum ShapeType() const { return myTShape->ShapeType(); }

  //! 返回自由标志。
  Standard_Boolean Free() const { return myTShape->Free(); }

  //! 设置自由标志。
  void Free(Standard_Boolean theIsFree) { myTShape->Free(theIsFree); }

  //! 返回锁定标志。
  Standard_Boolean Locked() const { return myTShape->Locked(); }

  //! 设置锁定标志。
  void Locked(Standard_Boolean theIsLocked) { myTShape->Locked(theIsLocked); }

  //! 返回修改标志。
  Standard_Boolean Modified() const { return myTShape->Modified(); }

  //! 设置修改标志。
  void Modified(Standard_Boolean theIsModified) { myTShape->Modified(theIsModified); }

  //! 返回检查标志。
  Standard_Boolean Checked() const { return myTShape->Checked(); }

  //! 设置检查标志。
  void Checked(Standard_Boolean theIsChecked) { myTShape->Checked(theIsChecked); }

  //! 返回可定向性标志。
  Standard_Boolean Orientable() const { return myTShape->Orientable(); }

  //! 设置可定向性标志。
  void Orientable(const Standard_Boolean theIsOrientable) { myTShape->Orientable(theIsOrientable); }

  //! 返回闭合性标志。
  Standard_Boolean Closed() const { return myTShape->Closed(); }

  //! 设置闭合性标志。
  void Closed(Standard_Boolean theIsClosed) { myTShape->Closed(theIsClosed); }

  //! 返回无限性标志。
  Standard_Boolean Infinite() const { return myTShape->Infinite(); }

  //! 设置无限性标志。
  void Infinite(Standard_Boolean theIsInfinite) { myTShape->Infinite(theIsInfinite); }

  //! 返回凸性标志。
  Standard_Boolean Convex() const { return myTShape->Convex(); }

  //! 设置凸性标志。
  void Convex(Standard_Boolean theIsConvex) { myTShape->Convex(theIsConvex); }

  //! 将形状的位置与thePosition相乘。
  void Move(const TopLoc_Location& thePosition, const Standard_Boolean theRaiseExc = Standard_True) {
    const gp_Trsf& aTrsf = thePosition.Transformation();
    if ((Abs(Abs(aTrsf.ScaleFactor()) - 1.) > TopLoc_Location::ScalePrec() || aTrsf.IsNegative()) && theRaiseExc) {
      // 异常
      throw Standard_DomainError("禁止使用带缩放变换的移动");
    }
    else {
      myLocation = thePosition * myLocation;
    }
  }

  //! 返回一个与<me>相似的形状，其位置与thePosition相乘。
  TopoDS_Shape Moved(const TopLoc_Location& thePosition, const Standard_Boolean theRaiseExc = Standard_True) const {
    TopoDS_Shape aShape(*this);
    aShape.Move(thePosition, theRaiseExc);
    return aShape;
  }

  //! 使用TopAbs包中的Reverse方法反转方向。
  void Reverse() { myOrient = TopAbs::Reverse(myOrient); }

  //! 返回一个与<me>相似的形状，其方向已使用TopAbs包中的Reverse方法反转。
  TopoDS_Shape Reversed() const {
    TopoDS_Shape aShape(*this);
    aShape.Reverse();
    return aShape;
  }

  //! 使用TopAbs包中的Complement方法补充方向。
  void Complement() { myOrient = TopAbs::Complement(myOrient); }

  //! 返回一个与<me>相似的形状，其方向已使用TopAbs包中的Complement方法补充。
  TopoDS_Shape Complemented() const {
    TopoDS_Shape aShape(*this);
    aShape.Complement();
    return aShape;
  }

  //! 通过与theOrient组合来更新形状的方向，使用TopAbs包中的Compose方法。
  void Compose(TopAbs_Orientation theOrient) { myOrient = TopAbs::Compose(myOrient, theOrient); }

  //! 返回一个与<me>相似的形状，其方向已与theOrient组合，使用TopAbs包中的Compose方法。
  TopoDS_Shape Composed(TopAbs_Orientation theOrient) const {
    TopoDS_Shape aShape(*this);
    aShape.Compose(theOrient);
    return aShape;
  }

  //! 返回直接子形状（子元素）的数量。
  //! @sa TopoDS_Iterator 用于访问子形状
  Standard_Integer NbChildren() const { return myTShape.IsNull() ? 0 : myTShape->NbChildren(); }

  //! 如果两个形状是伙伴，则返回True，即它们共享相同的TShape。位置和方向可以不同。
  Standard_Boolean IsPartner(const TopoDS_Shape& theOther) const { return (myTShape == theOther.myTShape); }

  //! 如果两个形状相同，则返回True，即它们共享相同的TShape且具有相同的位置。方向可以不同。
  Standard_Boolean IsSame(const TopoDS_Shape& theOther) const {
    return myTShape == theOther.myTShape
      && myLocation == theOther.myLocation;
  }

  //! 如果两个形状相等，则返回True，即它们共享相同的TShape、相同的位置和相同的方向。
  Standard_Boolean IsEqual(const TopoDS_Shape& theOther) const {
    return myTShape == theOther.myTShape
      && myLocation == theOther.myLocation
      && myOrient == theOther.myOrient;
  }

  Standard_Boolean operator == (const TopoDS_Shape& theOther) const { return IsEqual(theOther); }

  //! IsEqual方法的否定。
  Standard_Boolean IsNotEqual(const TopoDS_Shape& theOther) const { return !IsEqual(theOther); }
  Standard_Boolean operator != (const TopoDS_Shape& theOther) const { return IsNotEqual(theOther); }

  //! 返回表示<me>的哈希值。该值在范围[1, theUpperBound]内。它由TShape和位置计算得出。不使用方向。
  //! @param theUpperBound 计算的哈希码必须在的范围的上限
  //! @return 计算出的哈希码，在范围[1, theUpperBound]内
  Standard_EXPORT Standard_Integer HashCode(Standard_Integer theUpperBound) const;

  //! 将<me>替换为一个新的形状，具有相同的方向和位置，以及一个新的TShape（具有相同的几何形状且没有子形状）。
  void EmptyCopy() { myTShape = myTShape->EmptyCopy(); }

  //! 返回一个新的形状，具有相同的方向和位置，以及一个新的TShape（具有相同的几何形状且没有子形状）。
  TopoDS_Shape EmptyCopied() const {
    TopoDS_Shape aShape(*this);
    aShape.EmptyCopy();
    return aShape;
  }

  void TShape(const Handle(TopoDS_TShape)& theTShape) { myTShape = theTShape; }

  //! 将我的内容转储到流中
  Standard_EXPORT void DumpJson(Standard_OStream& theOStream, Standard_Integer theDepth = -1) const;

private:

  Handle(TopoDS_TShape) myTShape;      // 底层形状的句柄
  TopLoc_Location myLocation;          // 局部坐标系位置
  TopAbs_Orientation myOrient;         // 形状方向

};

//! 计算给定形状的哈希码，范围在[1, theUpperBound]内
//! @param theShape 要计算哈希码的形状
//! @param theUpperBound 计算的哈希码必须在的范围的上限
//! @return 计算出的哈希码，在范围[1, theUpperBound]内
inline Standard_Integer HashCode(const TopoDS_Shape& theShape, const Standard_Integer theUpperBound) {
  return theShape.HashCode(theUpperBound);
}

#endif // _TopoDS_Shape_HeaderFile