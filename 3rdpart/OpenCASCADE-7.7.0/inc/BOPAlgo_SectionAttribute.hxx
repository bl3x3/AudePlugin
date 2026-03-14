#ifndef _BOPAlgo_SectionAttribute_HeaderFile
#define _BOPAlgo_SectionAttribute_HeaderFile

//! 该类是相交算法使用的标志的容器
class BOPAlgo_SectionAttribute {
public:

  //! 默认构造函数
  BOPAlgo_SectionAttribute()
    : myApproximation(Standard_True),
    myPCurve1(Standard_True),
    myPCurve2(Standard_True) {
  }

  //! 构造函数
  BOPAlgo_SectionAttribute(const Standard_Boolean theAproximation,
    const Standard_Boolean thePCurveOnS1,
    const Standard_Boolean thePCurveOnS2)
    : myApproximation(theAproximation),
    myPCurve1(thePCurveOnS1),
    myPCurve2(thePCurveOnS2) {
  }

  //! 设置近似标志
  void Approximation(const Standard_Boolean theApprox) {
    myApproximation = theApprox;
  }

  //! 设置在形状S1上的参数曲线标志
  void PCurveOnS1(const Standard_Boolean thePCurveOnS1) {
    myPCurve1 = thePCurveOnS1;
  }

  //! 设置在形状S2上的参数曲线标志
  void PCurveOnS2(const Standard_Boolean thePCurveOnS2) {
    myPCurve2 = thePCurveOnS2;
  }

  //! 返回近似标志
  Standard_Boolean Approximation() const {
    return myApproximation;
  }

  //! 返回在形状S1上的参数曲线标志
  Standard_Boolean PCurveOnS1() const {
    return myPCurve1;
  }

  //! 返回在形状S2上的参数曲线标志
  Standard_Boolean PCurveOnS2() const {
    return myPCurve2;
  }

protected:

private:

  Standard_Boolean myApproximation;
  Standard_Boolean myPCurve1;
  Standard_Boolean myPCurve2;
};

#endif // _BOPAlgo_SectionAttribute_HeaderFile