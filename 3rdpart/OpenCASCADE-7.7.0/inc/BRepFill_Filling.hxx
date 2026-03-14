#ifndef _BRepFill_Filling_HeaderFile
#define _BRepFill_Filling_HeaderFile

#include <BRepFill_SequenceOfEdgeFaceAndOrder.hxx>
#include <BRepFill_SequenceOfFaceAndOrder.hxx>
#include <GeomAbs_Shape.hxx>
#include <GeomPlate_BuildPlateSurface.hxx>
#include <GeomPlate_SequenceOfPointConstraint.hxx>
#include <TopoDS_Face.hxx>
#include <TopTools_DataMapOfShapeShape.hxx>
#include <TopTools_ListOfShape.hxx>
#include <TopTools_SequenceOfShape.hxx>

#include <memory>

class TopoDS_Edge;
class gp_Pnt;

//! N边填充
//! 此算法可用于根据以下条件构建面：
//! * 一组定义面边界的边以及一些支撑面必须满足的约束条件
//! * 一组边和点，用于定义支撑面必须满足的某些约束条件
//! * 一个初始曲面，该曲面会被变形以满足约束条件
//! * 一组用于控制约束的参数。
//!
//! 面的支撑面是通过对初始曲面进行变形来计算的，以满足给定的约束条件。
//! 这组边界边定义了面的线框。
//!
//! 如果没有给定初始曲面，算法会自动计算。
//! 如果边集不相连（自由约束），则会自动计算缺失的边。
//!
//! 限制条件：
//! * 如果某些约束条件不兼容，算法将不会考虑这些约束。
//! 因此，在包含不兼容情况的区域内，约束条件将无法得到满足。
//! * 定义面边界的约束条件必须按顺序输入，以形成连续的线框。
//!
//! 其他应用场景：
//! * 对面进行变形以满足内部约束条件
//! * 对面进行变形以提高与相连面的Gi连续性
class BRepFill_Filling {
public:

  DEFINE_STANDARD_ALLOC

    //! 构造函数
    Standard_EXPORT BRepFill_Filling(const Standard_Integer Degree = 3,
      const Standard_Integer NbPtsOnCur = 15, const Standard_Integer NbIter = 2,
      const Standard_Boolean Anisotropie = Standard_False, const Standard_Real Tol2d = 0.00001,
      const Standard_Real Tol3d = 0.0001, const Standard_Real TolAng = 0.01, const Standard_Real TolCurv = 0.1,
      const Standard_Integer MaxDeg = 8, const Standard_Integer MaxSegments = 9);

  //! 设置用于控制约束的公差值。
  //! Tol2d：
  //! Tol3d：它是支撑面与约束之间允许的最大距离
  //! TolAng：它是面的法线与约束之间允许的最大角度
  //! TolCurv：它是面与约束之间允许的最大曲率差
  Standard_EXPORT void SetConstrParam(const Standard_Real Tol2d = 0.00001,
    const Standard_Real Tol3d = 0.0001, const Standard_Real TolAng = 0.01, const Standard_Real TolCurv = 0.1);

  //! 设置用于求解的参数。
  //! 这些参数的默认值是为了在质量和性能之间取得良好的平衡而选择的。
  //! Degree：它是计算曲面变形时要最小化的能量准则的阶数。
  //! 默认值为3
  //! 推荐值为i + 2，其中i是约束的最大阶数。
  //! NbPtsOnCur：它是边离散化的平均点数。
  //! NbIter：它是该过程的最大迭代次数。
  //! 每次迭代时，离散化点的数量会增加。
  //! Anisotropie：
  Standard_EXPORT void SetResolParam(const Standard_Integer Degree = 3,
    const Standard_Integer NbPtsOnCur = 15, const Standard_Integer NbIter = 2, const Standard_Boolean Anisotropie = Standard_False);

  //! 设置用于曲面逼近的参数
  Standard_EXPORT void SetApproxParam(const Standard_Integer MaxDeg = 8, const Standard_Integer MaxSegments = 9);

  //! 加载初始曲面
  //! 初始曲面必须具有正交的局部坐标，
  //! 即曲面在每一点的偏导数dS/du和dS/dv必须正交。
  //! 如果不满足此条件，可能会导致结果曲面出现扭曲。
  Standard_EXPORT void LoadInitSurface(const TopoDS_Face& aFace);

  //! 添加一个新的约束，该约束同时定义了面的线框的一条边
  //! Order：约束的阶数：
  //! GeomAbs_C0：曲面必须通过边的三维表示
  //! GeomAbs_G1：曲面必须通过边的三维表示，并与边的第一个面保持相切
  //! GeomAbs_G2：曲面必须通过边的三维表示，并与边的第一个面保持相切和曲率一致
  Standard_EXPORT Standard_Integer Add(const TopoDS_Edge& anEdge, const GeomAbs_Shape Order, const Standard_Boolean IsBound = Standard_True);

  //! 添加一个新的约束，该约束同时定义了面的线框的一条边
  //! Order：约束的阶数：
  //! GeomAbs_C0：曲面必须通过边的三维表示
  //! GeomAbs_G1：曲面必须通过边的三维表示，并与给定的面保持相切
  //! GeomAbs_G2：曲面必须通过边的三维表示，并与给定的面保持相切和曲率一致
  Standard_EXPORT Standard_Integer Add(const TopoDS_Edge& anEdge, const TopoDS_Face& Support, const GeomAbs_Shape Order,
    const Standard_Boolean IsBound = Standard_True);

  //! 在面上添加一个自由约束。对应的边必须自动重新计算。
  //! 它始终是一个边界。
  Standard_EXPORT Standard_Integer Add(const TopoDS_Face& Support, const GeomAbs_Shape Order);

  //! 添加一个点约束
  Standard_EXPORT Standard_Integer Add(const gp_Pnt& Point);

  //! 添加一个点约束。
  Standard_EXPORT Standard_Integer Add(const Standard_Real U, const Standard_Real V, const TopoDS_Face& Support, const GeomAbs_Shape Order);

  //! 构建结果面
  Standard_EXPORT void Build();

  Standard_EXPORT Standard_Boolean IsDone() const;

  Standard_EXPORT TopoDS_Face Face() const;

  //! 返回由形状 <S> 生成的形状列表。
  Standard_EXPORT const TopTools_ListOfShape& Generated(const TopoDS_Shape& S);

  Standard_EXPORT Standard_Real G0Error() const;

  Standard_EXPORT Standard_Real G1Error() const;

  Standard_EXPORT Standard_Real G2Error() const;

  Standard_EXPORT Standard_Real G0Error(const Standard_Integer Index);

  Standard_EXPORT Standard_Real G1Error(const Standard_Integer Index);

  Standard_EXPORT Standard_Real G2Error(const Standard_Integer Index);

private:

  //! 向构建器添加约束
  Standard_EXPORT void AddConstraints(const BRepFill_SequenceOfEdgeFaceAndOrder& SeqOfConstraints);

  //! 构建最大长度的线框
  Standard_EXPORT void BuildWires(TopTools_ListOfShape& EdgeList, TopTools_ListOfShape& WireList);

  //! 找到未来边的端点，以填补线框之间的空洞。
  //! 仅适用于凸轮廓
  Standard_EXPORT void FindExtremitiesOfHoles(const TopTools_ListOfShape& WireList, TopTools_SequenceOfShape& VerSeq) const;

private:

  std::shared_ptr<GeomPlate_BuildPlateSurface> myBuilder;
  BRepFill_SequenceOfEdgeFaceAndOrder myBoundary;
  BRepFill_SequenceOfEdgeFaceAndOrder myConstraints;
  BRepFill_SequenceOfFaceAndOrder myFreeConstraints;
  GeomPlate_SequenceOfPointConstraint myPoints;
  TopTools_DataMapOfShapeShape myOldNewMap;
  TopTools_ListOfShape myGenerated;
  TopoDS_Face myFace;
  TopoDS_Face myInitFace;
  Standard_Real myTol2d;
  Standard_Real myTol3d;
  Standard_Real myTolAng;
  Standard_Real myTolCurv;
  Standard_Integer myMaxDeg;
  Standard_Integer myMaxSegments;
  Standard_Integer myDegree;
  Standard_Integer myNbPtsOnCur;
  Standard_Integer myNbIter;
  Standard_Boolean myAnisotropie;
  Standard_Boolean myIsInitFaceGiven;
  Standard_Boolean myIsDone;
};

#endif // _BRepFill_Filling_HeaderFile