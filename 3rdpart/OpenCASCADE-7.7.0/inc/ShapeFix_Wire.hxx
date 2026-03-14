#ifndef _ShapeFix_Wire_HeaderFile
#define _ShapeFix_Wire_HeaderFile

#include <Standard.hxx>

#include <Standard_Integer.hxx>
#include <Standard_Real.hxx>
#include <ShapeFix_Root.hxx>
#include <TopoDS_Wire.hxx>
#include <ShapeExtend_Status.hxx>
class ShapeFix_Edge;
class ShapeAnalysis_Wire;
class TopoDS_Wire;
class TopoDS_Face;
class ShapeExtend_WireData;
class Geom_Surface;
class TopLoc_Location;
class ShapeAnalysis_WireOrder;

class ShapeFix_Wire;
DEFINE_STANDARD_HANDLE(ShapeFix_Wire, ShapeFix_Root)

//! 此类提供一组修复线框（Wire）的工具。
//!
//! 这些工具以 Fix...() 方法组织，分为两个层级：
//!
//! 层级1：高级方法 - 每个方法修复一个独立问题，通常处理单个边或两个相邻边的连接。
//! 这些方法需谨慎使用并按正确顺序调用，因为部分方法存在依赖关系。
//!
//! 层级2：公共接口（API） - 组合多个高级方法并按适当顺序调用，为整个线框提供一组一致的修复。
//! 可通过标志位 Fix..Mode()（见下文）控制从公共层级方法中调用高级层级方法。
//!
//! 修复可通过三种方式实现：
//! 1. 增加边或顶点的公差
//! 2. 修改拓扑（在线框中添加/删除/替换边和/或替换边中的顶点）
//! 3. 修改几何（移动顶点或调整边曲线端点至顶点，或重新计算边的曲线）
//!
//! 当修复存在多种方式时（如通过增加公差或移动顶点），将根据以下标志选择：
//! ModifyTopologyMode - 允许修改拓扑。此标志可在修复独立（自由）面上的线框时设置，
//! 对于属于壳的面应取消设置。
//! ModifyGeometryMode - 允许修改几何。
//!
//! 本CDL中 Fix() 方法的描述顺序大致对应最优调用顺序。
//!
//! 注意：大多数修复方法要求 ShapeExtend_WireData 中的边已排序，因此必须在其他修复前调用 FixReorder()。
//!
//! ShapeFix_Wire 需在修复前通过以下数据初始化：
//! a) 线框（TopoDS_Wire 或 ShapeExtend_Wire）
//! b) 面或曲面
//! c) 精度
//! d) 最大尾部角度和宽度
//! 可通过调用相应方法（LoadWire、SetFace 或 SetSurface、SetPrecision、SetMaxTailAngle 和 SetMaxTailWidth）初始化，
//! 或通过 Load 方法加载已填充的 ShapeAnalisis_Wire。

class ShapeFix_Wire : public ShapeFix_Root {
public:

  //! 空构造函数，创建带有默认标志的空对象
  Standard_EXPORT ShapeFix_Wire();

  //! 创建带有默认标志的新对象，并为其准备数据（使用线框和面的所有数据加载分析器）
  Standard_EXPORT ShapeFix_Wire(const TopoDS_Wire& wire, const TopoDS_Face& face, const Standard_Real prec);

  //! 将所有模式设置为默认值
  Standard_EXPORT void ClearModes();

  //! 清除所有状态
  Standard_EXPORT void ClearStatuses();

  //! 使用线框和面的所有数据加载分析器，并清除所有修复状态
  Standard_EXPORT void Init(const TopoDS_Wire& wire, const TopoDS_Face& face, const Standard_Real prec);

  //! 使用已准备好的所有数据加载分析器，并清除所有修复状态
  //! 若分析器包含面，则无需通过 SetFace 或 SetSurface 设置
  Standard_EXPORT void Init(const Handle(ShapeAnalysis_Wire)& saw);

  //! 加载线框数据，并清除所有修复状态
  Standard_EXPORT void Load(const TopoDS_Wire& wire);

  //! 加载线框数据，并清除所有修复状态
  Standard_EXPORT void Load(const Handle(ShapeExtend_WireData)& sbwd);

  //! 设置线框的工作面
  void SetFace(const TopoDS_Face& face);

  //! 设置线框的曲面
  void SetSurface(const Handle(Geom_Surface)& surf);

  //! 设置线框的曲面（带位置）
  void SetSurface(const Handle(Geom_Surface)& surf, const TopLoc_Location& loc);

  //! 设置工作精度（同时设置根类和分析器）
  Standard_EXPORT virtual void SetPrecision(const Standard_Real prec) Standard_OVERRIDE;

  //! 设置允许的最大尾部角度（弧度）
  Standard_EXPORT void SetMaxTailAngle(const Standard_Real theMaxTailAngle);

  //! 设置允许的最大尾部宽度
  Standard_EXPORT void SetMaxTailWidth(const Standard_Real theMaxTailWidth);

  //! 判断线框是否已加载
  Standard_Boolean IsLoaded() const;

  //! 判断线框和面是否已加载
  Standard_Boolean IsReady() const;

  //! 返回工作线框中的边数
  Standard_EXPORT Standard_Integer NbEdges() const;

  //! 通过基本 Brep_Builder 生成结果线框
  TopoDS_Wire Wire() const;

  //! 通过 BRepAPI_MakeWire 生成结果线框
  TopoDS_Wire WireAPIMake() const;

  //! 返回分析器（工作工具）
  Handle(ShapeAnalysis_Wire) Analyzer() const;

  //! 返回工作线框数据
  const Handle(ShapeExtend_WireData)& WireData() const;

  //! 返回工作面（Analyzer.Face()）
  const TopoDS_Face& Face() const;

  //! 返回（可修改的）标志，定义修复时是否允许修改线框拓扑（添加/删除边等）
  Standard_Boolean& ModifyTopologyMode();

  //! 返回（可修改的）标志，定义 Fix..() 方法是否允许修改边和顶点的几何
  Standard_Boolean& ModifyGeometryMode();

  //! 返回（可修改的）标志，定义 Fix..() 方法是否允许修改边的 RemoveLoop
  Standard_Integer& ModifyRemoveLoopMode();

  //! 返回（可修改的）标志，定义是否将线框闭合（通过对首尾边调用 FixDegenerated() 和 FixConnected() 等方法）
  Standard_Boolean& ClosedWireMode();

  //! 返回（可修改的）标志，定义在 FixEdgeCurves 存在歧义时是否优先使用线框的 2D 表示（True）而非 3D
  Standard_Boolean& PreferencePCurveMode();

  //! 返回（可修改的）标志，定义工具是否尝试先通过更改曲线范围（即使用相交、极值、投影）修复间隙
  Standard_Boolean& FixGapsByRangesMode();

  Standard_Integer& FixReorderMode();

  Standard_Integer& FixSmallMode();

  Standard_Integer& FixConnectedMode();

  Standard_Integer& FixEdgeCurvesMode();

  Standard_Integer& FixDegeneratedMode();

  Standard_Integer& FixSelfIntersectionMode();

  Standard_Integer& FixLackingMode();

  Standard_Integer& FixGaps3dMode();

  //! 返回（可修改的）对应 Fix..() 方法的标志，定义该方法是否会被 APIFix() 调用：
  //! -1 默认
  //! 1 调用该方法
  //! 0 不调用该方法
  Standard_Integer& FixGaps2dMode();

  Standard_Integer& FixReversed2dMode();

  Standard_Integer& FixRemovePCurveMode();

  Standard_Integer& FixAddPCurveMode();

  Standard_Integer& FixRemoveCurve3dMode();

  Standard_Integer& FixAddCurve3dMode();

  Standard_Integer& FixSeamMode();

  Standard_Integer& FixShiftedMode();

  Standard_Integer& FixSameParameterMode();

  Standard_Integer& FixVertexToleranceMode();

  Standard_Integer& FixNotchedEdgesMode();

  Standard_Integer& FixSelfIntersectingEdgeMode();

  Standard_Integer& FixIntersectingEdgesMode();

  //! 返回（可修改的）对应 Fix..() 方法的标志，定义该方法是否会被公共层级的对应 Fix..() 方法调用：
  //! -1 默认
  //! 1 调用该方法
  //! 0 不调用该方法
  Standard_Integer& FixNonAdjacentIntersectingEdgesMode();

  Standard_Integer& FixTailMode();

  //! 执行所有可用修复。若通过 Fix..Mode() 标志显式开启或关闭某个修复，
  //! 则根据该标志决定是否调用该修复。否则（标志为默认值），是否调用取决于具体情况：
  //! 某些修复在线框边顺序不正确时不调用或受限，或取决于其他模式。
  //!
  //! Perform() 的修复顺序和默认行为：
  //! FixReorder
  //! FixSmall（若 !TopoMode 或线框未排序，则 lockvtx 为 true）
  //! FixConnected（线框已排序时）
  //! FixEdgeCurves（线框未排序时不执行 FixShifted）
  //! FixDegenerated（线框已排序时）
  //! FixSelfIntersection（线框已排序且 ClosedMode 为 True 时）
  //! FixLacking（线框已排序时）
  Standard_EXPORT Standard_Boolean Perform();

  //! 使用 WireOrder 类执行分析并重新排序线框中的边。标志 <theModeBoth> 决定是否在必要时使用混合模式。
  Standard_EXPORT Standard_Boolean FixReorder(Standard_Boolean theModeBoth = Standard_False);

  //! 对线框中的所有边应用 FixSmall(num)
  Standard_EXPORT Standard_Integer FixSmall(const Standard_Boolean lockvtx, const Standard_Real precsmall = 0.0);

  //! 对线框中的所有边应用 FixConnected(num)
  //! 仅当标志 ClosedMode 为 True 时处理首边和末边的连接
  //! 若 <prec> 为 -1，则采用 MaxTolerance()
  Standard_EXPORT Standard_Boolean FixConnected(const Standard_Real prec = -1.0);

  //! 组合处理边的 3D 曲线和参数曲线（PCurve）的修复。修复顺序和默认行为：
  //! ShapeFix_Edge::FixReversed2d
  //! ShapeFix_Edge::FixRemovePCurve（仅在强制时）
  //! ShapeFix_Edge::FixAddPCurve
  //! ShapeFix_Edge::FixRemoveCurve3d（仅在强制时）
  //! ShapeFix_Edge::FixAddCurve3d
  //! FixSeam,
  //! FixShifted,
  //! ShapeFix_Edge::FixSameParameter
  Standard_EXPORT Standard_Boolean FixEdgeCurves();

  //! 对线框中的所有边应用 FixDegenerated(num)
  //! 仅当标志 ClosedMode 为 True 时处理首边和末边的连接
  Standard_EXPORT Standard_Boolean FixDegenerated();

  //! 对线框中的所有边应用 FixSelfIntersectingEdge(num) 和 FixIntersectingEdges(num)，
  //! 并对所有满足 num2 >= num1 + 2 的边对 (num1, num2) 应用 FixIntersectingEdges(num1, num2)，
  //! 若存在错误边则移除
  Standard_EXPORT Standard_Boolean FixSelfIntersection();

  //! 对线框中的所有边应用 FixLacking(num)
  //! 仅当标志 ClosedMode 为 True 时处理首边和末边的连接
  //! 若 <force> 为 False（默认），则使用顶点间精度检测连接性；否则使用顶点公差和 Analyzer.Precision() 的最小值。
  //! 因此，<force> 会导致插入缺失边以替代公差较大的顶点。
  Standard_EXPORT Standard_Boolean FixLacking(const Standard_Boolean force = Standard_False);

  //! 修复线框以使其良好闭合。独立于 ClosedMode 标志和各修复模式，
  //! 对首尾边执行 FixConnected、FixDegenerated 和 FixLacking。
  //! 若 <prec> 为 -1，则采用 MaxTolerance()
  Standard_EXPORT Standard_Boolean FixClosed(const Standard_Real prec = -1.0);

  //! 修复相邻边的 3D 曲线端点间隙，使用 myPrecision 检测间隙
  Standard_EXPORT Standard_Boolean FixGaps3d();

  //! 修复相邻边的参数曲线（PCurve）端点间隙，使用 myPrecision 检测间隙
  Standard_EXPORT Standard_Boolean FixGaps2d();

  //! 按预先计算的 WireOrder 重新排序线框中的边
  Standard_EXPORT Standard_Boolean FixReorder(const ShapeAnalysis_WireOrder& wi);

  //! 修复零长度边以将其移除。若边长度为零（相对于精度或 <precsmall> 中的较小值），则应移除：
  //! - 若两端顶点相同，可直接移除
  //! - 若 lockvtx 为 False，移除边并将其端点合并到前一条边
  //! - 若 lockvtx 为 True，必须保留该边
  Standard_EXPORT Standard_Boolean FixSmall(const Standard_Integer num, const Standard_Boolean lockvtx, const Standard_Real precsmall);

  //! 修复相邻边（前一条边和当前边），强制使顶点（前一条边的终点 - 当前边的起点）为同一顶点
  //! 使用初始精度检测，若 <prec> 更大则使用 <prec>
  //! 若 <prec> 为 -1，则采用 MaxTolerance()
  Standard_EXPORT Standard_Boolean FixConnected(const Standard_Integer num, const Standard_Real prec);

  //! 修复接缝边。接缝边有两条参数曲线（一条正向，一条反向），需将正向参数曲线设为第一条。
  //!
  //! 注意：接缝边中参数曲线的正确顺序取决于其方向（即线框的方向、边的遍历方法等）。
  //! 由于 ShapeExtend_WireData 表示的线框始终为正向（方向由边表示），以下情况可正确工作：
  //! 1. 通过 ShapeExtend_WireData::Wire..() 方法生成的线框添加到正向面（方向可后续应用）
  //! 2. 从面提取的线框方向未与面的方向组合
  Standard_EXPORT Standard_Boolean FixSeam(const Standard_Integer num);

  //! 修复参数曲线因闭合曲面参数范围偏移导致的错位（如通过投影 3D 曲线生成参数曲线时沿接缝的情况）。
  //! 比较每对相邻边，若端点距离接近曲面参数范围，尝试连接它们。
  //! 还可检测并修复所有参数曲线已连接但超出曲面参数边界的情况。
  //! 除 ShapeFix_Wire 的 FixShifted 外，还执行更复杂的退化点检查，并处理如球面由两条子午线表示的特殊情况。
  Standard_EXPORT Standard_Boolean FixShifted();

  //! 修复退化边。检查 <num> 号边或 <num-1> 与 <num> 号边之间的点是否为支撑曲面上的奇点。
  //! 若检测到奇点，要么在 <num> 号边前添加新的退化边，要么将 <num> 号边设为退化边。
  Standard_EXPORT Standard_Boolean FixDegenerated(const Standard_Integer num);

  //! 修复缺失边。检测两条相邻边在 2D 空间是否断开（但在 3D 空间连接），
  //! 若是则增加顶点公差或添加新边（2D 直线）以闭合线框。
  //! 返回 True 表示已添加边或增加公差。
  Standard_EXPORT Standard_Boolean FixLacking(const Standard_Integer num, const Standard_Boolean force = Standard_False);

  Standard_EXPORT Standard_Boolean FixNotchedEdges();

  //! 修复第 num-1 和 num 号边的 3D 曲线端点间隙。使用 myPrecision 检测间隙。
  //! 若 convert 为 True，将曲线转换为 B 样条以调整。
  Standard_EXPORT Standard_Boolean FixGap3d(const Standard_Integer num, const Standard_Boolean convert = Standard_False);

  //! 修复第 num-1 和 num 号边的参数曲线端点间隙。使用 myPrecision 检测间隙。
  //! 若 convert 为 True，将参数曲线转换为 B 样条以调整。
  Standard_EXPORT Standard_Boolean FixGap2d(const Standard_Integer num, const Standard_Boolean convert = Standard_False);

  Standard_EXPORT Standard_Boolean FixTails();

  Standard_Boolean StatusReorder(const ShapeExtend_Status status) const;

  Standard_Boolean StatusSmall(const ShapeExtend_Status status) const;

  Standard_Boolean StatusConnected(const ShapeExtend_Status status) const;

  Standard_Boolean StatusEdgeCurves(const ShapeExtend_Status status) const;

  Standard_Boolean StatusDegenerated(const ShapeExtend_Status status) const;

  Standard_Boolean StatusSelfIntersection(const ShapeExtend_Status status) const;

  Standard_Boolean StatusLacking(const ShapeExtend_Status status) const;

  Standard_Boolean StatusClosed(const ShapeExtend_Status status) const;

  Standard_Boolean StatusGaps3d(const ShapeExtend_Status status) const;

  Standard_Boolean StatusGaps2d(const ShapeExtend_Status status) const;

  Standard_Boolean StatusNotches(const ShapeExtend_Status status) const;

  //! 查询已执行的 API 修复过程的状态。每个 Status..() 方法提供对应公共层级 Fix..() 方法的最后一次调用信息：
  //! OK  : 未检测到问题；未执行修复
  //! DONE: 检测到并成功修复问题
  //! FAIL: 无法修复问题
  Standard_Boolean StatusRemovedSegment() const;

  Standard_Boolean StatusFixTails(const ShapeExtend_Status status) const;

  //! 查询高级层级 Fix... 方法的最后一次调用状态。详情见对应方法；通用状态：
  //! OK  : 未检测到问题；未执行修复
  //! DONE: 检测到并成功修复问题
  //! FAIL: 无法修复问题
  Standard_Boolean LastFixStatus(const ShapeExtend_Status status) const;

  //! 返回线框修复工具
  Handle(ShapeFix_Edge) FixEdgeTool() const;

  DEFINE_STANDARD_RTTIEXT(ShapeFix_Wire, ShapeFix_Root)

protected:

  //! 若进行了替换操作，则更新 WireData。由于线框中同一边可出现多次（与其他形状类型不同），此操作必要。
  Standard_EXPORT void UpdateWire();

  Handle(ShapeFix_Edge) myFixEdge;
  Handle(ShapeAnalysis_Wire) myAnalyzer;
  Standard_Boolean myGeomMode;
  Standard_Boolean myTopoMode;
  Standard_Boolean myClosedMode;
  Standard_Boolean myPreference2d;
  Standard_Boolean myFixGapsByRanges;
  Standard_Integer myFixReversed2dMode;
  Standard_Integer myFixRemovePCurveMode;
  Standard_Integer myFixAddPCurveMode;
  Standard_Integer myFixRemoveCurve3dMode;
  Standard_Integer myFixAddCurve3dMode;
  Standard_Integer myFixSeamMode;
  Standard_Integer myFixShiftedMode;
  Standard_Integer myFixSameParameterMode;
  Standard_Integer myFixVertexToleranceMode;
  Standard_Integer myFixNotchedEdgesMode;
  Standard_Integer myFixSelfIntersectingEdgeMode;
  Standard_Integer myFixIntersectingEdgesMode;
  Standard_Integer myFixNonAdjacentIntersectingEdgesMode;
  Standard_Integer myFixTailMode;
  Standard_Integer myRemoveLoopMode;
  Standard_Integer myFixReorderMode;
  Standard_Integer myFixSmallMode;
  Standard_Integer myFixConnectedMode;
  Standard_Integer myFixEdgeCurvesMode;
  Standard_Integer myFixDegeneratedMode;
  Standard_Integer myFixSelfIntersectionMode;
  Standard_Integer myFixLackingMode;
  Standard_Integer myFixGaps3dMode;
  Standard_Integer myFixGaps2dMode;
  Standard_Integer myLastFixStatus;
  Standard_Integer myStatusReorder;
  Standard_Integer myStatusSmall;
  Standard_Integer myStatusConnected;
  Standard_Integer myStatusEdgeCurves;
  Standard_Integer myStatusDegenerated;
  Standard_Integer myStatusClosed;
  Standard_Integer myStatusSelfIntersection;
  Standard_Integer myStatusLacking;
  Standard_Integer myStatusGaps3d;
  Standard_Integer myStatusGaps2d;
  Standard_Boolean myStatusRemovedSegment;
  Standard_Integer myStatusNotches;
  Standard_Integer myStatusFixTails;
  Standard_Real myMaxTailAngleSine;
  Standard_Real myMaxTailWidth;

private:

  //! 检测并修复 <num> 号边的自相交参数曲线。修复方式有两种：
  //! - 切除参数曲线上的自相交环（生成 C0 连续的参数曲线），同时增加边的公差以满足 SameParameter 要求。
  //! - 增加边中靠近自相交点的顶点的公差，使该点包含在公差范围内。
  //! 仅当 ModifyGeometryMode 为 True 时考虑第一种方法，此时选择公差增加较小的方式。
  Standard_EXPORT Standard_Boolean FixSelfIntersectingEdge(const Standard_Integer num);

  //! 检测相邻边是否相交，通过以下方式修复：增加顶点公差、将顶点移动至交点、将边切割至交点。
  //! 若设置了 ModifyTopologyMode 标志，还可在边被交点完全切割时发出移除边的信号。
  Standard_EXPORT Standard_Boolean FixIntersectingEdges(const Standard_Integer num);

  //! 检测 <num1> 和 <num2> 号边是否相交，通过增加靠近交点的顶点的公差修复。
  Standard_EXPORT Standard_Boolean FixIntersectingEdges(const Standard_Integer num1, const Standard_Integer num2);

  Standard_EXPORT void FixDummySeam(const Standard_Integer num);
};

#include <ShapeFix_Wire.lxx>

#endif // _ShapeFix_Wire_HeaderFile