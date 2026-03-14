#ifndef _Geom_BSplineSurface_HeaderFile
#define _Geom_BSplineSurface_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <Precision.hxx>
#include <GeomAbs_BSplKnotDistribution.hxx>
#include <GeomAbs_Shape.hxx>
#include <Standard_Integer.hxx>
#include <TColgp_HArray2OfPnt.hxx>
#include <TColStd_HArray2OfReal.hxx>
#include <TColStd_HArray1OfReal.hxx>
#include <TColStd_HArray1OfInteger.hxx>
#include <Geom_BoundedSurface.hxx>
#include <TColgp_Array2OfPnt.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <TColStd_Array2OfReal.hxx>
#include <TColgp_Array1OfPnt.hxx>

class gp_Pnt;
class gp_Vec;
class Geom_Curve;
class gp_Trsf;
class Geom_Geometry;

class Geom_BSplineSurface;
DEFINE_STANDARD_HANDLE(Geom_BSplineSurface, Geom_BoundedSurface)

//! 描述一个B样条曲面。
//! 在每个参数方向上，B样条曲面可以是：
//! - 均匀或非均匀的，
//! - 有理或非有理的，
//! - 周期性或非周期性的。
//! B样条曲面由以下元素定义：
//! - u和v参数方向的次数，
//! - u和v参数方向的周期性特征，
//! - 控制点网格（极点）表（若曲面为有理曲面，则包含关联的权值），
//! - 节点表及其对应的重数。
//! Geom_BSplineSurface的次数受系统限制（最大值为25），该值可通过MaxDegree函数获取。
//!
//! 极点与权值
//! 极点和权值通过两个二维数组管理：
//! - 极点表：二维数组存储gp_Pnt点，
//! - 权值表：二维数组存储实数值。
//! 极点和权值数组的边界为：
//! - 行边界：1到NbUPoles（若曲面在u方向非周期性），其中NbUPoles为u方向的极点数，
//! - 列边界：1到NbVPoles（若曲面在v方向非周期性），其中NbVPoles为v方向的极点数。
//! 极点用于塑造和调整曲面形状，构成矩形网格。
//! 若曲面非周期性：
//! - 点(1,1)、(NbUPoles,1)、(1,NbVPoles)和(NbUPoles,NbVPoles)为曲面的四个参数"角点"。
//! - 第一列和最后一列极点定义v参数方向的边界曲线（对应v参数边界的等参数曲线）。
//! - 第一行和最后一行极点定义u参数方向的边界曲线（对应u参数边界的等参数曲线）。
//! 若曲面为周期性，上述几何特性不成立。
//! 权值的几何意义较难定义，但其对精确表示二次曲面非常有用。若所有权值相等，曲面为多项式曲面（非有理曲面），
//! 这是一种常用的特殊情况。权值仅在有理曲面中有效，有理特性按参数方向独立定义（如u方向有理、v方向非有理）。
//!
//! 节点与重数
//! Geom_BSplineSurface的节点表由两个严格递增的实数序列组成（每个参数方向一个），重数定义节点的重复次数。
//! B样条曲面由多个连续的多项式或有理曲面片组成，节点是划分这些曲面片的等参数曲线参数。
//! 某参数方向上节点的重数与曲面在该节点处的连续性阶数相关：
//! 节点(i)处的连续性阶数 = 次数 - 重数(i)，
//! 其中：
//! - 次数为该参数方向的B样条次数，
//! - 重数(i)为该节点在对应参数方向的重数。
//! 特殊情况（节点在某参数方向等距分布）：
//! - "Uniform"（均匀）：所有权重重数为1。
//! - "Quasi-uniform"（准均匀）：所有权重重数为1，首尾节点重数为次数+1。
//! - "Piecewise Bezier"（分段贝塞尔）：所有内部节点重数为次数，首尾节点重数为次数+1，曲面在该方向由贝塞尔片拼接而成。
//! 若曲面在某参数方向非周期性，节点和重数表的范围为1到NbKnots（NbKnots为该方向的节点数）。
//! 若曲面在某参数方向周期性，且该方向有k个周期节点和p个周期极点：
//! - 周期定义为：period = Knot(k+1) - Knot(1)，
//! - 极点和节点表在该方向可视为无限循环表，满足：Knot(i+k) = Knot(i) + period，Pole(i+p) = Pole(i)。
//! 注：周期性B样条曲面的数据结构比非周期性复杂。
//!
//! 参考文献：
//! . 《A survey of curve and surface methods in CAD》Wolfgang BOHM, CAGD 1 (1984)
//! . 《On de Boor-like algorithms and blossoming》Wolfgang BOEHM, cagd 5 (1988)
//! . 《Blossoming and knot insertion algorithms for B-spline curves》Ronald N. GOLDMAN
//! . 《Modelisation des surfaces en CAO》Henri GIAUME, Peugeot SA
//! . 《Curves and Surfaces for Computer Aided Geometric Design》Gerald Farin
class Geom_BSplineSurface : public Geom_BoundedSurface {
public:

  //! 创建非有理B样条曲面（权值默认值为1）。
  //! 需满足以下条件：
  //! 0 < UDegree <= MaxDegree，
  //! UKnots.Length() == UMults.Length() >= 2，
  //! UKnots(i) < UKnots(i+1)（节点严格递增），
  //! 1 <= UMults(i) <= UDegree。
  //! 对于u方向非周期性曲面，首尾节点的重数可为UDegree+1（若需曲面起止点位于首尾极点，推荐此设置）。
  //! 对于u方向周期性曲面，首尾节点的重数必须相同。
  //! 非周期性曲面的u方向：Poles.ColLength() == Sum(UMults(i)) - UDegree - 1 >= 2，
  //! 周期性曲面的u方向：Poles.ColLength() == Sum(UMults(i))（首尾节点除外）。
  //! v方向条件与u方向对称（行长度对应极点行数）。
  Standard_EXPORT Geom_BSplineSurface(const TColgp_Array2OfPnt& Poles,
    const TColStd_Array1OfReal& UKnots,
    const TColStd_Array1OfReal& VKnots,
    const TColStd_Array1OfInteger& UMults,
    const TColStd_Array1OfInteger& VMults,
    const Standard_Integer UDegree, const Standard_Integer VDegree,
    const Standard_Boolean UPeriodic = Standard_False, const Standard_Boolean VPeriodic = Standard_False);

  //! 创建有理B样条曲面（显式指定权值）。
  //! 条件与非有理构造函数相同，权值表需与极点表维度一致。
  Standard_EXPORT Geom_BSplineSurface(const TColgp_Array2OfPnt& Poles,
    const TColStd_Array2OfReal& Weights,
    const TColStd_Array1OfReal& UKnots,
    const TColStd_Array1OfReal& VKnots,
    const TColStd_Array1OfInteger& UMults,
    const TColStd_Array1OfInteger& VMults,
    const Standard_Integer UDegree,
    const Standard_Integer VDegree,
    const Standard_Boolean UPeriodic = Standard_False, const Standard_Boolean VPeriodic = Standard_False);

  //! 交换u和v参数方向。
  //! 操作包括：
  //! - 转置极点和权值表，
  //! - 交换节点和重数表，
  //! - 交换连续性、有理/周期性特征，
  //! - 反转曲面方向。
  Standard_EXPORT void ExchangeUV();

  //! 设置曲面u方向周期性。
  //! 修改曲面使其在u参数方向周期性。
  //! 周期性条件：曲面在该方向闭合，且节点序列满足周期性。
  //! 通过FirstUKnotIndex和LastUKnotIndex计算首尾节点索引I1和I2，周期为Knots(I1) - Knots(I2)，
  //! 操作将修改节点和极点表。
  //! 异常：若曲面在u方向未闭合，抛出Standard_ConstructionError。
  Standard_EXPORT void SetUPeriodic();

  //! 设置曲面v方向周期性（功能与SetUPeriodic对称）。
  Standard_EXPORT void SetVPeriodic();

  //! 对周期性曲面的参数进行归一化（非周期性曲面无操作）。
  Standard_EXPORT void PeriodicNormalization(Standard_Real& U, Standard_Real& V) const;

  //! 设置u方向周期性曲面的节点原点（指定索引的节点为周期起点）。
  //! 修改节点和极点表，使索引Index的节点成为周期原点。
  //! 异常：非周期性曲面抛出Standard_NoSuchObject，索引越界抛出Standard_DomainError。
  Standard_EXPORT void SetUOrigin(const Standard_Integer Index);

  //! 设置v方向周期性曲面的节点原点（功能与SetUOrigin对称）。
  Standard_EXPORT void SetVOrigin(const Standard_Integer Index);

  //! 取消u方向周期性（若已非周期性则无操作）。
  //! 修改节点和极点表，转换为非周期性曲面。
  Standard_EXPORT void SetUNotPeriodic();

  //! 取消v方向周期性（功能与SetUNotPeriodic对称）。
  Standard_EXPORT void SetVNotPeriodic();

  //! 反转u参数方向（修改曲面方向，参数边界不变）。
  //! 操作将修改节点和极点表，调用基类虚函数。
  Standard_EXPORT void UReverse() Standard_OVERRIDE;

  //! 反转v参数方向（功能与UReverse对称）。
  Standard_EXPORT void VReverse() Standard_OVERRIDE;

  //! 计算反转u方向后的对应参数值。
  //! 对于B样条曲面，返回UFirst + ULast - U（UFirst/ULast为u方向参数边界）。
  Standard_EXPORT Standard_Real UReversedParameter(const Standard_Real U) const Standard_OVERRIDE;

  //! 计算反转v方向后的对应参数值（功能与UReversedParameter对称）。
  Standard_EXPORT Standard_Real VReversedParameter(const Standard_Real V) const Standard_OVERRIDE;

  //! 提升曲面次数（u和v方向分别提升至指定次数）。
  //! 修改极点、权值和重数表，节点表不变。若指定次数不大于当前次数则无操作。
  //! 异常：次数超过MaxDegree抛出Standard_ConstructionError。
  Standard_EXPORT void IncreaseDegree(const Standard_Integer UDegree, const Standard_Integer VDegree);

  //! 在u方向节点表中插入节点（带重数）。
  //! 若节点值已存在：Add=true时增加重数，Add=false时设置为重数M。
  //! 节点相等性判断基于ParametricTolerance和数值精度。
  //! 警告：重数为0或负数时忽略，新重数不超过对应方向次数。
  //! 异常：插入节点超出曲面参数边界时抛出Standard_ConstructionError。
  Standard_EXPORT void InsertUKnots(const TColStd_Array1OfReal& Knots, const TColStd_Array1OfInteger& Mults, const Standard_Real ParametricTolerance = 0.0, const Standard_Boolean Add = Standard_True);

  //! 在v方向节点表中插入节点（功能与InsertUKnots对称）。
  Standard_EXPORT void InsertVKnots(const TColStd_Array1OfReal& Knots, const TColStd_Array1OfInteger& Mults, const Standard_Real ParametricTolerance = 0.0, const Standard_Boolean Add = Standard_True);

  //! 降低u方向指定节点的重数（M=0时删除节点）。
  //! 使用两种算法重新计算极点，若结果误差小于Tolerance则返回true，否则返回false。
  //! 低容差防止曲面变形，高容差允许曲面"平滑"变化。
  //! 异常：节点索引越界抛出Standard_OutOfRange。
  Standard_EXPORT Standard_Boolean RemoveUKnot(const Standard_Integer Index, const Standard_Integer M, const Standard_Real Tolerance);

  //! 降低v方向指定节点的重数（功能与RemoveUKnot对称）。
  Standard_EXPORT Standard_Boolean RemoveVKnot(const Standard_Integer Index, const Standard_Integer M, const Standard_Real Tolerance);

  //! 增加u方向指定节点的重数至M（M需大于当前重数且<=次数）。
  //! 异常：索引越界或M超出范围时抛出异常。
  Standard_EXPORT void IncreaseUMultiplicity(const Standard_Integer UIndex, const Standard_Integer M);

  //! 批量增加u方向区间[FromI1, ToI2]内节点的重数至M（可用于生成分段贝塞尔曲面）。
  //! 异常：区间越界或M不满足条件时抛出异常。
  Standard_EXPORT void IncreaseUMultiplicity(const Standard_Integer FromI1, const Standard_Integer ToI2, const Standard_Integer M);

  //! 按步长递增u方向区间内节点的重数。
  //! 异常：区间越界或重数超过次数时抛出异常。
  Standard_EXPORT void IncrementUMultiplicity(const Standard_Integer FromI1, const Standard_Integer ToI2, const Standard_Integer Step);

  //! 增加v方向指定节点的重数（功能与IncreaseUMultiplicity对称）。
  Standard_EXPORT void IncreaseVMultiplicity(const Standard_Integer VIndex, const Standard_Integer M);

  //! 批量增加v方向区间内节点的重数（功能与IncreaseUMultiplicity对称）。
  Standard_EXPORT void IncreaseVMultiplicity(const Standard_Integer FromI1, const Standard_Integer ToI2, const Standard_Integer M);

  //! 按步长递增v方向区间内节点的重数（功能与IncrementUMultiplicity对称）。
  Standard_EXPORT void IncrementVMultiplicity(const Standard_Integer FromI1, const Standard_Integer ToI2, const Standard_Integer Step);

  //! 在u方向插入单个节点（指定值和重数）。
  //! 异常：节点值超出边界或重数非法时抛出异常。
  Standard_EXPORT void InsertUKnot(const Standard_Real U, const Standard_Integer M, const Standard_Real ParametricTolerance, const Standard_Boolean Add = Standard_True);

  //! 在v方向插入单个节点（功能与InsertUKnot对称）。
  Standard_EXPORT void InsertVKnot(const Standard_Real V, const Standard_Integer M, const Standard_Real ParametricTolerance, const Standard_Boolean Add = Standard_True);

  //! 按参数区间分割曲面（u方向[U1,U2]，v方向[V1,V2]）。
  //! 修改控制点，首尾点不保证连续。容差参数用于判断边界与节点的重合性。
  //! 警告：分割后曲面可能闭合（即使原曲面未闭合）。
  //! 异常：区间逆序或周期曲面超出周期长度时抛出Standard_DomainError。
  Standard_EXPORT void Segment(const Standard_Real U1, const Standard_Real U2, const Standard_Real V1, const Standard_Real V2,
    const Standard_Real theUTolerance = Precision::PConfusion(),
    const Standard_Real theVTolerance = Precision::PConfusion());

  //! 检查并分割曲面（若区间与当前边界重合则不操作）。
  //! 功能与Segment相同，但保留原边界的周期性。
  Standard_EXPORT void CheckAndSegment(const Standard_Real U1, const Standard_Real U2, const Standard_Real V1, const Standard_Real V2,
    const Standard_Real theUTolerance = Precision::PConfusion(),
    const Standard_Real theVTolerance = Precision::PConfusion());

  //! 修改u方向指定节点的值（保持节点顺序）。
  //! 异常：索引越界或新值破坏节点递增顺序时抛出异常。
  Standard_EXPORT void SetUKnot(const Standard_Integer UIndex, const Standard_Real K);

  //! 替换u方向所有节点（不修改重数）。
  //! 异常：节点序列非递增或索引越界时抛出异常。
  Standard_EXPORT void SetUKnots(const TColStd_Array1OfReal& UK);

  //! 修改u方向指定节点的值并增加重数。
  //! 异常：索引越界、新值非法或重数超限（需小于次数）时抛出异常。
  Standard_EXPORT void SetUKnot(const Standard_Integer UIndex, const Standard_Real K, const Standard_Integer M);

  //! 修改v方向指定节点的值（功能与SetUKnot对称）。
  Standard_EXPORT void SetVKnot(const Standard_Integer VIndex, const Standard_Real K);

  //! 替换v方向所有节点（功能与SetUKnots对称）。
  Standard_EXPORT void SetVKnots(const TColStd_Array1OfReal& VK);

  //! 修改v方向指定节点的值并增加重数（功能与SetUKnot对称）。
  Standard_EXPORT void SetVKnot(const Standard_Integer VIndex, const Standard_Real K, const Standard_Integer M);

  //! 在u方向节点表中定位参数U的位置。
  //! WithKnotRepetition=true时考虑重节点的重复表示，否则去重。
  //! 返回区间[I1,I2]，满足UKnots(I1) <= U <= UKnots(I2)，公差为ParametricTolerance。
  Standard_EXPORT void LocateU(const Standard_Real U, const Standard_Real ParametricTolerance, Standard_Integer& I1, Standard_Integer& I2, const Standard_Boolean WithKnotRepetition = Standard_False) const;

  //! 在v方向节点表中定位参数V的位置（功能与LocateU对称）。
  Standard_EXPORT void LocateV(const Standard_Real V, const Standard_Real ParametricTolerance, Standard_Integer& I1, Standard_Integer& I2, const Standard_Boolean WithKnotRepetition = Standard_False) const;

  //! 修改指定极点坐标（不影响权值，适用于非有理曲面）。
  //! 异常：极点点索引越界时抛出异常。
  Standard_EXPORT void SetPole(const Standard_Integer UIndex, const Standard_Integer VIndex, const gp_Pnt& P);

  //! 修改指定极点坐标和权值（适用于有理曲面）。
  //! 异常：权值<=精度或索引越界时抛出异常。
  Standard_EXPORT void SetPole(const Standard_Integer UIndex, const Standard_Integer VIndex, const gp_Pnt& P, const Standard_Real Weight);

  //! 修改指定列的极点（v索引固定，u索引遍历）。
  //! 异常：v索引或极点数组越界时抛出异常。
  Standard_EXPORT void SetPoleCol(const Standard_Integer VIndex, const TColgp_Array1OfPnt& CPoles);

  //! 修改指定列的极点和权值（功能与SetPoleCol对称，带权值）。
  //! 异常：权值数组维度不匹配或权值非法时抛出异常。
  Standard_EXPORT void SetPoleCol(const Standard_Integer VIndex, const TColgp_Array1OfPnt& CPoles, const TColStd_Array1OfReal& CPoleWeights);

  //! 修改指定行的极点和权值（功能与SetPoleCol对称，行方向）。
  Standard_EXPORT void SetPoleRow(const Standard_Integer UIndex, const TColgp_Array1OfPnt& CPoles, const TColStd_Array1OfReal& CPoleWeights);

  //! 修改指定行的极点（不带权值）。
  Standard_EXPORT void SetPoleRow(const Standard_Integer UIndex, const TColgp_Array1OfPnt& CPoles);

  //! 修改指定极点的权值（可将非有理曲面转为有理曲面）。
  //! 异常：权值非法或索引越界时抛出异常。
  Standard_EXPORT void SetWeight(const Standard_Integer UIndex, const Standard_Integer VIndex, const Standard_Real Weight);

  //! 修改指定列的权值。
  //! 异常：v索引越界或权值数组越界/非法时抛出异常。
  Standard_EXPORT void SetWeightCol(const Standard_Integer VIndex, const TColStd_Array1OfReal& CPoleWeights);

  //! 修改指定行的权值（功能与SetWeightCol对称）。
  Standard_EXPORT void SetWeightRow(const Standard_Integer UIndex, const TColStd_Array1OfReal& CPoleWeights);

  //! 移动参数(U,V)处的点至目标点P（通过调整指定范围内的极点）。
  //! 返回实际参与调整的极点范围，若计算失败则范围为0。
  //! 异常：索引范围非法时抛出异常。
  Standard_EXPORT void MovePoint(const Standard_Real U, const Standard_Real V, const gp_Pnt& P, const Standard_Integer UIndex1, const Standard_Integer UIndex2, const Standard_Integer VIndex1, const Standard_Integer VIndex2, Standard_Integer& UFirstIndex, Standard_Integer& ULastIndex, Standard_Integer& VFirstIndex, Standard_Integer& VLastIndex);

  //! 判断u方向是否闭合（首尾极点行相等，公差为gp精度）。
  Standard_EXPORT Standard_Boolean IsUClosed() const Standard_OVERRIDE;

  //! 判断v方向是否闭合（功能与IsUClosed对称）。
  Standard_EXPORT Standard_Boolean IsVClosed() const Standard_OVERRIDE;

  //! 判断u方向连续性是否为N阶（N>=0）。
  Standard_EXPORT Standard_Boolean IsCNu(const Standard_Integer N) const Standard_OVERRIDE;

  //! 判断v方向连续性是否为N阶（功能与IsCNu对称）。
  Standard_EXPORT Standard_Boolean IsCNv(const Standard_Integer N) const Standard_OVERRIDE;

  //! 判断u方向是否为周期性（通过SetUPeriodic设置）。
  Standard_EXPORT Standard_Boolean IsUPeriodic() const Standard_OVERRIDE;

  //! 判断u方向是否为有理曲面（行权值不全相等）。
  Standard_EXPORT Standard_Boolean IsURational() const;

  //! 判断v方向是否为周期性（功能与IsUPeriodic对称）。
  Standard_EXPORT Standard_Boolean IsVPeriodic() const Standard_OVERRIDE;

  //! 判断v方向是否为有理曲面（列权值不全相等）。
  Standard_EXPORT Standard_Boolean IsVRational() const;

  //! 返回曲面的参数边界（U1,U2,V1,V2）。
  //! 注：仅当首尾节点重数为次数+1时，边界等于节点表的首尾值。
  Standard_EXPORT void Bounds(Standard_Real& U1, Standard_Real& U2, Standard_Real& V1, Standard_Real& V2) const Standard_OVERRIDE;

  //! 返回曲面的整体连续性（取u/v方向最小值）。
  //! 取值：C0（几何连续）、C1（一阶导连续）、C2（二阶导连续）、C3（三阶导连续）、CN（无限阶连续）。
  Standard_EXPORT GeomAbs_Shape Continuity() const Standard_OVERRIDE;

  //! 返回u方向参数起点对应的节点索引（边界等参数曲线）。
  Standard_EXPORT Standard_Integer FirstUKnotIndex() const;

  //! 返回v方向参数起点对应的节点索引（功能与FirstUKnotIndex对称）。
  Standard_EXPORT Standard_Integer FirstVKnotIndex() const;

  //! 返回u方向参数终点对应的节点索引。
  Standard_EXPORT Standard_Integer LastUKnotIndex() const;

  //! 返回v方向参数终点对应的节点索引（功能与LastUKnotIndex对称）。
  Standard_EXPORT Standard_Integer LastVKnotIndex() const;

  //! 返回u方向节点数。
  Standard_EXPORT Standard_Integer NbUKnots() const;

  //! 返回u方向极点数。
  Standard_EXPORT Standard_Integer NbUPoles() const;

  //! 返回v方向节点数。
  Standard_EXPORT Standard_Integer NbVKnots() const;

  //! 返回v方向极点数。
  Standard_EXPORT Standard_Integer NbVPoles() const;

  //! 返回指定索引的极点坐标。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT const gp_Pnt& Pole(const Standard_Integer UIndex, const Standard_Integer VIndex) const;

  //! 返回极点表（需与当前极点数匹配）。
  Standard_EXPORT void Poles(TColgp_Array2OfPnt& P) const;

  //! 返回极点表引用。
  Standard_EXPORT const TColgp_Array2OfPnt& Poles() const;

  //! 返回u方向次数。
  Standard_EXPORT Standard_Integer UDegree() const;

  //! 返回u方向指定索引的节点值。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT Standard_Real UKnot(const Standard_Integer UIndex) const;

  //! 返回u方向节点分布类型（Uniform/QuasiUniform/PiecewiseBezier/NonUniform）。
  Standard_EXPORT GeomAbs_BSplKnotDistribution UKnotDistribution() const;

  //! 返回u方向节点表（需与节点数匹配）。
  Standard_EXPORT void UKnots(TColStd_Array1OfReal& Ku) const;

  //! 返回u方向节点表引用。
  Standard_EXPORT const TColStd_Array1OfReal& UKnots() const;

  //! 返回u方向节点序列（包含重节点的重复项）。
  //! 异常：数组长度不匹配时抛出异常（长度需为NbUPoles + UDegree + 1）。
  Standard_EXPORT void UKnotSequence(TColStd_Array1OfReal& Ku) const;

  //! 返回u方向节点序列引用。
  Standard_EXPORT const TColStd_Array1OfReal& UKnotSequence() const;

  //! 返回u方向指定节点的重数。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT Standard_Integer UMultiplicity(const Standard_Integer UIndex) const;

  //! 返回u方向重数表（需与节点数匹配）。
  Standard_EXPORT void UMultiplicities(TColStd_Array1OfInteger& Mu) const;

  //! 返回u方向重数表引用。
  Standard_EXPORT const TColStd_Array1OfInteger& UMultiplicities() const;

  //! 返回v方向次数。
  Standard_EXPORT Standard_Integer VDegree() const;

  //! 返回v方向指定索引的节点值。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT Standard_Real VKnot(const Standard_Integer VIndex) const;

  //! 返回v方向节点分布类型（功能与UKnotDistribution对称）。
  Standard_EXPORT GeomAbs_BSplKnotDistribution VKnotDistribution() const;

  //! 返回v方向节点表（功能与UKnots对称）。
  Standard_EXPORT void VKnots(TColStd_Array1OfReal& Kv) const;

  //! 返回v方向节点表引用。
  Standard_EXPORT const TColStd_Array1OfReal& VKnots() const;

  //! 返回v方向节点序列（包含重节点的重复项，功能与UKnotSequence对称）。
  Standard_EXPORT void VKnotSequence(TColStd_Array1OfReal& Kv) const;

  //! 返回v方向节点序列引用。
  Standard_EXPORT const TColStd_Array1OfReal& VKnotSequence() const;

  //! 返回v方向指定节点的重数。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT Standard_Integer VMultiplicity(const Standard_Integer VIndex) const;

  //! 返回v方向重数表（功能与UMultiplicities对称）。
  Standard_EXPORT void VMultiplicities(TColStd_Array1OfInteger& Mv) const;

  //! 返回v方向重数表引用。
  Standard_EXPORT const TColStd_Array1OfInteger& VMultiplicities() const;

  //! 返回指定极点的权值。
  //! 异常：索引越界时抛出异常。
  Standard_EXPORT Standard_Real Weight(const Standard_Integer UIndex, const Standard_Integer VIndex) const;

  //! 返回权值表（需与极点数匹配）。
  Standard_EXPORT void Weights(TColStd_Array2OfReal& W) const;

  //! 返回权值表指针（适用于有理曲面）。
  Standard_EXPORT const TColStd_Array2OfReal* Weights() const;

  //! 计算曲面在(U,V)处的0阶导数（点坐标）。
  Standard_EXPORT void D0(const Standard_Real U, const Standard_Real V, gp_Pnt& P) const Standard_OVERRIDE;

  //! 计算曲面在(U,V)处的1阶导数（点坐标、u向和v向导数）。
  //! 异常：曲面连续性不足C1时抛出异常。
  Standard_EXPORT void D1(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V) const Standard_OVERRIDE;

  //! 计算曲面在(U,V)处的2阶导数（含交叉导数）。
  //! 异常：曲面连续性不足C2时抛出异常。
  Standard_EXPORT void D2(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV) const Standard_OVERRIDE;

  //! 计算曲面在(U,V)处的3阶导数（含高阶交叉导数）。
  //! 异常：曲面连续性不足C3时抛出异常。
  Standard_EXPORT void D3(const Standard_Real U, const Standard_Real V, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV, gp_Vec& D3U, gp_Vec& D3V, gp_Vec& D3UUV, gp_Vec& D3UVV) const Standard_OVERRIDE;

  //! 计算曲面在(U,V)处的任意阶导数（Nu阶u导，Nv阶v导）。
  //! 异常：连续性不足或阶数非法时抛出异常。
  Standard_EXPORT gp_Vec DN(const Standard_Real U, const Standard_Real V, const Standard_Integer Nu, const Standard_Integer Nv) const Standard_OVERRIDE;

  //! 计算局部区域内的0阶导数（指定节点区间内的曲面片）。
  //! 异常：区间无效（FromUK1 >= ToUK2）时抛出异常。
  Standard_EXPORT void LocalD0(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2, gp_Pnt& P) const;

  //! 计算局部区域内的1阶导数（功能与LocalD0对称，需局部连续性C1）。
  Standard_EXPORT void LocalD1(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V) const;

  //! 计算局部区域内的2阶导数（需局部连续性C2）。
  Standard_EXPORT void LocalD2(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV) const;

  //! 计算局部区域内的3阶导数（需局部连续性C3）。
  Standard_EXPORT void LocalD3(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2, gp_Pnt& P, gp_Vec& D1U, gp_Vec& D1V, gp_Vec& D2U, gp_Vec& D2V, gp_Vec& D2UV, gp_Vec& D3U, gp_Vec& D3V, gp_Vec& D3UUV, gp_Vec& D3UVV) const;

  //! 计算局部区域内的任意阶导数（需局部连续性匹配阶数）。
  Standard_EXPORT gp_Vec LocalDN(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2, const Standard_Integer Nu, const Standard_Integer Nv) const;

  //! 计算局部节点区间内的曲面点（U/V可超出区间，按局部定义计算）。
  //! 异常：区间无效时抛出异常。
  Standard_EXPORT gp_Pnt LocalValue(const Standard_Real U, const Standard_Real V, const Standard_Integer FromUK1, const Standard_Integer ToUK2, const Standard_Integer FromVK1, const Standard_Integer ToVK2) const;

  //! 生成u参数等参数曲线（返回B样条曲线）。
  Standard_EXPORT Handle(Geom_Curve) UIso(const Standard_Real U) const Standard_OVERRIDE;

  //! 生成v参数等参数曲线（功能与UIso对称）。
  Standard_EXPORT Handle(Geom_Curve) VIso(const Standard_Real V) const Standard_OVERRIDE;

  //! 生成u参数等参数曲线（可选择是否尝试转换为非有理曲线）。
  Standard_EXPORT Handle(Geom_Curve) UIso(const Standard_Real U, const Standard_Boolean CheckRational) const;

  //! 生成v参数等参数曲线（功能与UIso对称，带有理检查）。
  Standard_EXPORT Handle(Geom_Curve) VIso(const Standard_Real V, const Standard_Boolean CheckRational) const;

  //! 对曲面应用几何变换T。
  Standard_EXPORT void Transform(const gp_Trsf& T) Standard_OVERRIDE;

  //! 返回系统允许的最大B样条次数（静态函数）。
  Standard_EXPORT static Standard_Integer MaxDegree();

  //! 根据三维空间容差Tolerance3D计算参数方向容差（UTolerance/VTolerance）。
  Standard_EXPORT void Resolution(const Standard_Real Tolerance3D, Standard_Real& UTolerance, Standard_Real& VTolerance);

  //! 创建曲面的副本（虚函数）。
  Standard_EXPORT Handle(Geom_Geometry) Copy() const Standard_OVERRIDE;

  //! 将曲面内容输出到流（用于调试）。
  Standard_EXPORT virtual void DumpJson(Standard_OStream& theOStream, Standard_Integer theDepth = -1) const Standard_OVERRIDE;

  DEFINE_STANDARD_RTTIEXT(Geom_BSplineSurface, Geom_BoundedSurface)

protected:

  //! 内部分割函数（带参数控制是否分割u/v方向）。
  void segment(const Standard_Real U1, const Standard_Real U2,
    const Standard_Real V1, const Standard_Real V2,
    const Standard_Real EpsU, const Standard_Real EpsV,
    const Standard_Boolean SegmentInU, const Standard_Boolean SegmentInV);

private:

  //! 重新计算u方向的节点属性（平面节点、分布类型、连续性）。
  Standard_EXPORT void UpdateUKnots();

  //! 重新计算v方向的节点属性（功能与UpdateUKnots对称）。
  Standard_EXPORT void UpdateVKnots();

  //! 成员变量声明
  Standard_Boolean urational;    //!< u方向是否为有理曲面
  Standard_Boolean vrational;    //!< v方向是否为有理曲面
  Standard_Boolean uperiodic;    //!< u方向是否为周期性
  Standard_Boolean vperiodic;    //!< v方向是否为周期性
  GeomAbs_BSplKnotDistribution uknotSet; //!< u方向节点分布类型
  GeomAbs_BSplKnotDistribution vknotSet; //!< v方向节点分布类型
  GeomAbs_Shape Usmooth;         //!< u方向连续性
  GeomAbs_Shape Vsmooth;         //!< v方向连续性
  Standard_Integer udeg;         //!< u方向次数
  Standard_Integer vdeg;         //!< v方向次数
  Handle(TColgp_HArray2OfPnt) poles;      //!< 极点数组（句柄）
  Handle(TColStd_HArray2OfReal) weights;   //!< 权值数组（句柄，有理曲面专用）
  Handle(TColStd_HArray1OfReal) ufknots;   //!< u方向平面节点（去重后）
  Handle(TColStd_HArray1OfReal) vfknots;   //!< v方向平面节点（去重后）
  Handle(TColStd_HArray1OfReal) uknots;    //!< u方向节点数组
  Handle(TColStd_HArray1OfReal) vknots;    //!< v方向节点数组
  Handle(TColStd_HArray1OfInteger) umults;  //!< u方向节点重数数组
  Handle(TColStd_HArray1OfInteger) vmults;  //!< v方向节点重数数组
  Standard_Real umaxderivinv;               //!< u方向最大导数逆（内部优化参数）
  Standard_Real vmaxderivinv;               //!< v方向最大导数逆（内部优化参数）
  Standard_Boolean maxderivinvok;           //!< 导数逆是否有效
};

#endif // _Geom_BSplineSurface_HeaderFile