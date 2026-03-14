#ifndef _ShapeAnalysis_Wire_HeaderFile
#define _ShapeAnalysis_Wire_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <TopoDS_Face.hxx>
#include <Standard_Integer.hxx>
#include <Standard_Transient.hxx>
#include <IntRes2d_SequenceOfIntersectionPoint.hxx>
#include <TColgp_SequenceOfPnt.hxx>
#include <TColStd_SequenceOfReal.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopTools_DataMapOfShapeListOfShape.hxx>
#include <TopTools_MapOfShape.hxx>
#include <ShapeExtend_Status.hxx>
class ShapeExtend_WireData;
class ShapeAnalysis_Surface;
class TopoDS_Wire;
class Geom_Surface;
class TopLoc_Location;
class ShapeAnalysis_WireOrder;
class Geom2d_Curve;
class gp_Pnt2d;
class TopoDS_Shape;
class TopoDS_Edge;

// 解决与X11头文件的名称冲突
#ifdef Status
#undef Status
#endif

class ShapeAnalysis_Wire;
DEFINE_STANDARD_HANDLE(ShapeAnalysis_Wire, Standard_Transient)

//! 此类提供对线框（Wire）的分析，以验证其是否符合CAS.CADE的要求。
//!
//! 提供的功能如下：
//! 1. 2D和3D边缘曲线方向的一致性
//! 2. 相邻边的连接性检查，涉及：
//!    a. 它们的顶点
//!    b. 它们的参数曲线（pcurve）
//!    c. 它们的3D曲线
//! 3. 边的顶点与其参数曲线和3D曲线的邻接性
//! 4. 线框是否闭合（考虑其3D和2D轮廓）
//! 5. 线框是否为其所在面的外边界（考虑参数曲线）
//!
//! 此类可与ShapeFix_Wire类配合使用，后者将修复此类检测到的问题。
//!
//! 此类的方法与ShapeFix_Wire类的方法相对应，例如CheckSmall与FixSmall。
//! 此类还包含一些辅助方法（如CheckOuterBound等），这些方法在ShapeFix_Wire中没有对应方法。
//!
//! 与ShapeFix_Wire的方法类似，此类的方法分为两个层级：
//! - 推荐使用的公共方法（最全面的方法是Perform）
//! - 高级方法，仅用于可选场景
//!
//! 要分析公共API检查方法的结果，请使用相应的Status...方法。
//! “高级”函数共享一个状态字段，该字段包含最后执行的“高级”方法的结果。
//! 可通过LastCheckStatus()方法查询该状态。
//!
//! 为了准备分析器，需要加载线框、设置面和精度。
class ShapeAnalysis_Wire : public Standard_Transient {
public:

  //! 空构造函数
  Standard_EXPORT ShapeAnalysis_Wire();

  //! 使用标准的TopoDS_Wire、面和精度创建对象
  Standard_EXPORT ShapeAnalysis_Wire(const TopoDS_Wire& wire, const TopoDS_Face& face, const Standard_Real precision);

  //! 使用WireData对象、面和精度创建对象
  Standard_EXPORT ShapeAnalysis_Wire(const Handle(ShapeExtend_WireData)& sbwd, const TopoDS_Face& face, const Standard_Real precision);

  //! 使用标准的TopoDS_Wire、面和精度初始化对象
  Standard_EXPORT void Init(const TopoDS_Wire& wire, const TopoDS_Face& face, const Standard_Real precision);

  //! 使用WireData对象、面和精度初始化对象
  Standard_EXPORT void Init(const Handle(ShapeExtend_WireData)& sbwd, const TopoDS_Face& face, const Standard_Real precision);

  //! 加载标准的TopoDS_Wire到对象中
  Standard_EXPORT void Load(const TopoDS_Wire& wire);

  //! 加载WireData对象到对象中
  Standard_EXPORT void Load(const Handle(ShapeExtend_WireData)& sbwd);

  //! 加载线框所在的面
  Standard_EXPORT void SetFace(const TopoDS_Face& face);

  //! 加载线框所在的曲面
  Standard_EXPORT void SetSurface(const Handle(Geom_Surface)& surface);

  //! 加载线框所在的曲面
  Standard_EXPORT void SetSurface(const Handle(Geom_Surface)& surface, const TopLoc_Location& location);

  Standard_EXPORT void SetPrecision(const Standard_Real precision);

  //! 重置所有状态和距离字段
  //! 不清除线框、面和精度
  Standard_EXPORT void ClearStatuses();

  //! 如果线框已加载且边数>0，则返回True
  Standard_Boolean IsLoaded() const;

  //! 如果IsLoaded为True且关联的面不为空，则返回True
  Standard_Boolean IsReady() const;

  //! 返回精度值
  Standard_Real Precision() const;

  //! 返回正在分析的线框对象
  const Handle(ShapeExtend_WireData)& WireData() const;

  //! 返回线框中的边数，如果未加载则返回0
  Standard_Integer NbEdges() const;

  //! 返回工作面
  const TopoDS_Face& Face() const;

  //! 返回工作曲面
  const Handle(ShapeAnalysis_Surface)& Surface() const;

  //! 按以下顺序执行所有检查：
  //! CheckOrder、CheckSmall、CheckConnected、CheckEdgeCurves、
  //! CheckDegenerated、CheckSelfIntersection、CheckLacking、CheckClosed
  //! 返回：如果至少有一个方法返回True，则返回True；
  //! 如需更深入的分析，请使用Status...(status)方法
  Standard_EXPORT Standard_Boolean Perform();

  //! 调用CheckOrder，如果线框已按首尾相接的顺序排列则返回False，否则返回True
  //! 标志<isClosed>定义线框是否闭合
  //! 标志<mode3d>定义使用的模式（3D或2D）
  Standard_EXPORT Standard_Boolean CheckOrder(const Standard_Boolean isClosed = Standard_True, const Standard_Boolean mode3d = Standard_True);

  //! 对每个边调用CheckConnected
  //! 返回：如果检测到至少一对未连接的边（不共享相同顶点），则返回True
  Standard_EXPORT Standard_Boolean CheckConnected(const Standard_Real prec = 0.0);

  //! 对每个边调用CheckSmall
  //! 返回：如果检测到至少一个小边，则返回True
  Standard_EXPORT Standard_Boolean CheckSmall(const Standard_Real precsmall = 0.0);

  //! 检查边的几何特性（2D和3D方向的一致性、曲线与顶点的邻接性等）。
  //! 检查顺序：
  //! 调用ShapeAnalysis_Edge检查：
  //! ShapeAnalysis_Edge::CheckCurve3dWithPCurve （1），
  //! ShapeAnalysis_Edge::CheckVertcesWithPCurve （2），
  //! ShapeAnalysis_Edge::CheckVertcesWithCurve3d（3），
  //! CheckSeam                                  （4）
  //! 附加检查：
  //! CheckGap3d                                 （5），
  //! CheckGap2d                                 （6），
  //! ShapeAnalysis_Edge::CheckSameParameter     （7）
  //! 返回：如果至少有一个检查返回True，则返回True
  //! 备注：括号中的数字表示可通过哪个DONEi或FAILi查询状态
  Standard_EXPORT Standard_Boolean CheckEdgeCurves();

  //! 对每个边调用CheckDegenerated
  //! 返回：如果检测到至少一个不正确的退化边，则返回True
  Standard_EXPORT Standard_Boolean CheckDegenerated();

  //! 检查线框是否闭合，对第一条和最后一条边执行CheckConnected、CheckDegenerated和CheckLacking
  //! 返回：如果至少有一个检查返回True，则返回True
  //! 状态：
  //! FAIL1或DONE1：参见CheckConnected
  //! FAIL2或DONE2：参见CheckDegenerated
  Standard_EXPORT Standard_Boolean CheckClosed(const Standard_Real prec = 0.0);

  //! 检查线框的自相交（考虑参数曲线）
  //! 查找自相交的边和每对相交的边。
  //! 警告：不检查每条边与其他所有边的相交（仅检查每对相邻边）
  //! 检查顺序：
  //! CheckSelfIntersectingEdge、CheckIntersectingEdges
  //! 返回：如果至少有一个检查返回True，则返回True
  //! 状态：FAIL1或DONE1 - 参见CheckSelfIntersectingEdge
  //!       FAIL2或DONE2 - 参见CheckIntersectingEdges
  Standard_EXPORT Standard_Boolean CheckSelfIntersection();

  //! 对每个边调用CheckLacking
  //! 返回：如果检测到至少一个缺失的边，则返回True
  Standard_EXPORT Standard_Boolean CheckLacking();

  Standard_EXPORT Standard_Boolean CheckGaps3d();

  Standard_EXPORT Standard_Boolean CheckGaps2d();

  Standard_EXPORT Standard_Boolean CheckCurveGaps();

  //! 分析线框中边的顺序，使用WireOrder类。
  //! 标志<isClosed>定义线框是否闭合
  //! 标志<theMode3D>定义3D或2D模式。
  //! 标志<theModeBoth>定义混合模式，此时<theMode3D>被忽略。
  //! 如果线框已按首尾相接的顺序排列则返回False，否则返回True。
  //! 使用返回的WireOrder对象进行更深入的分析。
  //! 状态：
  //! OK   ：边的方向相同，边的顺序相同
  //! DONE1：边的方向相同，边的顺序不同
  //! DONE2：与DONE1相同，且间隙大于myPrecision
  //! DONE3：边的方向不同（某些需要反转）
  //! DONE4：与DONE3相同，且间隙大于myPrecision
  //! FAIL ：算法失败（无法检测顺序）
  Standard_EXPORT Standard_Boolean CheckOrder(ShapeAnalysis_WireOrder& sawo,
    Standard_Boolean isClosed = Standard_True,
    Standard_Boolean theMode3D = Standard_True,
    Standard_Boolean theModeBoth = Standard_False);

  //! 检查相连的边（第num条和前一条）。
  //! 使用<SBWD>中的起始精度进行测试，如果<prec>更大则使用<prec>。
  //! 考虑顶点。
  //! 返回：如果边通过公共顶点连接则返回False，否则返回True
  //! 状态 ：
  //! OK    ：顶点（第num-1条边的末端和第num条边的起始端）已相同
  //! DONE1 ：完全混乱（gp::Resolution）
  //! DONE2 ：在<SBWD>的起始<preci>精度下混乱
  //! DONE3 ：在<prec>精度下混乱，但在<preci>精度下不混乱
  //! FAIL1 ：不混乱
  //! FAIL2 ：不混乱，但反转第num条边后在<preci>精度下混乱
  Standard_EXPORT Standard_Boolean CheckConnected(const Standard_Integer num, const Standard_Real prec = 0.0);

  //! 检查边的长度是否不大于myPreci或precsmall（如果precsmall更小）
  //! 返回：如果其长度大于精度，则返回False
  //! 状态：
  //! OK   ：边既不小也不退化
  //! DONE1：边很小，顶点相同
  //! DONE2：边很小，顶点不同
  //! FAIL ：没有3D曲线和参数曲线
  Standard_EXPORT Standard_Boolean CheckSmall(const Standard_Integer num, const Standard_Real precsmall = 0.0);

  //! 检查接缝参数曲线的方向是否正确
  //! 返回：如果给定边不是接缝或方向正确，则返回False（状态OK）
  //! C1 - FORWARD边的当前参数曲线，
  //! C2 - REVERSED边的当前参数曲线（如果返回True，接缝的这些曲线应交换），
  //! cf, cl - 曲线上的第一个和最后一个参数
  //! 状态：
  //! OK   ：参数曲线正确或边不是接缝
  //! DONE ：接缝参数曲线应交换
  Standard_EXPORT Standard_Boolean CheckSeam(const Standard_Integer num, Handle(Geom2d_Curve)& C1, Handle(Geom2d_Curve)& C2, Standard_Real& cf, Standard_Real& cl);

  //! 检查接缝参数曲线的方向是否正确
  //! 参见前一个函数了解详细信息
  Standard_EXPORT Standard_Boolean CheckSeam(const Standard_Integer num);

  //! 检查两个相邻边之间是否有退化边。
  //! 将参数空间中对应于奇点的点填充到dgnr1和dgnr2中（要么是需要用退化边填充的间隙，要么是已填充的间隙）
  //! 返回：如果没有奇点或边已退化，则返回False，否则返回True
  //! 状态：
  //! OK   ：没有曲面奇点，或边已退化
  //! DONE1：应插入退化边（2D中有间隙）
  //! DONE2：边<num>应设为退化边（重新计算参数曲线并设置标志）
  //! FAIL1：与退化边相邻的边中至少有一条没有参数曲线
  //! FAIL2：边被标记为退化且没有参数曲线，但未检测到奇点
  Standard_EXPORT Standard_Boolean CheckDegenerated(const Standard_Integer num, gp_Pnt2d& dgnr1, gp_Pnt2d& dgnr2);

  //! 检查两个相邻边之间是否有退化边。
  //! 备注：调用前一个函数
  //! 状态：参见上面的函数了解详细信息
  Standard_EXPORT Standard_Boolean CheckDegenerated(const Standard_Integer num);

  //! 检查边之间的3D间隙（3D曲线）。
  //! 检查第num条边和前一条边的3D曲线末端之间的距离。
  //! 可通过MinDistance3d查询该距离。
  //!
  //! 返回：如果状态为DONE，则返回True
  //! 状态：
  //! OK   ：间隙小于myPrecision
  //! DONE ：间隙大于myPrecision
  //! FAIL ：边没有3D曲线
  Standard_EXPORT Standard_Boolean CheckGap3d(const Standard_Integer num = 0);

  //! 检查边之间的2D间隙（参数曲线）。
  //! 检查第num条边和前一条边的参数曲线末端之间的距离。
  //! 可通过MinDistance2d查询该距离。
  //!
  //! 返回：如果状态为DONE，则返回True
  //! 状态：
  //! OK   ：间隙小于基于myPrecision的参数精度
  //! DONE ：间隙大于基于myPrecision的参数精度
  //! FAIL ：边没有参数曲线
  Standard_EXPORT Standard_Boolean CheckGap2d(const Standard_Integer num = 0);

  //! 检查第num条边的3D曲线上的点与由其参数曲线生成的曲面上的点之间的间隙。
  //! 可通过MinDistance3d查询该距离。
  //!
  //! 返回：如果状态为DONE，则返回True
  //! 状态：
  //! OK   ：间隙小于myPrecision
  //! DONE ：间隙大于myPrecision
  //! FAIL ：边没有3D曲线
  Standard_EXPORT Standard_Boolean CheckCurveGap(const Standard_Integer num = 0);

  //! 检查第num条边是否自相交。
  //! 仅当交点不在边的两个末端顶点之外时，才报告自相交。
  //! 返回：如果边自相交，则返回True。
  //! 如果返回True，还会填充交点序列、对应的3D点（仅那些不在顶点范围内的点）
  //! 状态：
  //! FAIL1 ：没有参数曲线
  //! FAIL2 ：没有顶点
  //! DONE1 ：发现自相交
  Standard_EXPORT Standard_Boolean CheckSelfIntersectingEdge(const Standard_Integer num, IntRes2d_SequenceOfIntersectionPoint& points2d, TColgp_SequenceOfPnt& points3d);

  Standard_EXPORT Standard_Boolean CheckSelfIntersectingEdge(const Standard_Integer num);

  //! 检查两条相邻边是否相交。
  //! 仅当交点不在边的公共末端顶点之外时，才报告相交。
  //! 返回：如果发现相交，则返回True。
  //! 如果返回True，还会填充交点序列、对应的3D点以及它们的误差（从一条边和另一条边计算的3D交点之间的半距离）
  //! 状态：
  //! FAIL1 ：没有参数曲线
  //! FAIL2 ：没有顶点
  //! DONE1 ：发现相交
  Standard_EXPORT Standard_Boolean CheckIntersectingEdges(const Standard_Integer num, IntRes2d_SequenceOfIntersectionPoint& points2d, TColgp_SequenceOfPnt& points3d, TColStd_SequenceOfReal& errors);

  //! 检查两条相邻边是否相交。
  //! 备注：调用前一个方法
  //! 状态：参见上面的函数了解详细信息
  Standard_EXPORT Standard_Boolean CheckIntersectingEdges(const Standard_Integer num);

  //! 检查第i条和第j条边是否相交。
  //! 备注：参见前一个方法了解详细信息
  Standard_EXPORT Standard_Boolean CheckIntersectingEdges(const Standard_Integer num1, const Standard_Integer num2, IntRes2d_SequenceOfIntersectionPoint& points2d, TColgp_SequenceOfPnt& points3d, TColStd_SequenceOfReal& errors);

  //! 检查第i条和第j条边是否相交。
  //! 备注：调用前一个方法。
  //! 状态：参见上面的函数了解详细信息
  Standard_EXPORT Standard_Boolean CheckIntersectingEdges(const Standard_Integer num1, const Standard_Integer num2);

  //! 检查边之间在2D中是否存在未被其公共顶点公差包含的间隙。
  //! 如果<Tolerance>大于0且小于顶点的公差，则使用该值进行检查。
  //! 返回：如果检测到未闭合的间隙，则返回True
  //! p2d1和p2d2是第<num-1>条边的终点和第<num>条边的起点在2D中的点。
  //! 状态：
  //! OK：没有缺失的边（3D和2D连接正常）
  //! FAIL1：边没有顶点（至少其中一条）
  //! FAIL2：边既不通过公共顶点连接，也没有重合的顶点
  //! FAIL3：边没有参数曲线
  //! DONE1：检测到无法通过公共顶点公差（或<Tolerance>值）闭合的间隙
  //! DONE2：（与DONE1一起设置）如果检测到间隙，且向量（p2d2 - p2d1）的方向与边的参数曲线方向相反（角度大于0.9*PI）
  Standard_EXPORT Standard_Boolean CheckLacking(const Standard_Integer num, const Standard_Real Tolerance, gp_Pnt2d& p2d1, gp_Pnt2d& p2d2);

  //! 检查边之间在2D中是否存在未被顶点公差包含的间隙
  //! 使用SBWD.thepreci的值。
  //! 返回：如果不需要插入边，则返回False
  //! 状态：
  //! OK    ：没有缺失的边（3D和2D连接正常）
  //! DONE1 ：只需增大顶点公差（2D间隙较小）
  //! DONE2 ：可以插入边（3D和2D间隙足够大）
  Standard_EXPORT Standard_Boolean CheckLacking(const Standard_Integer num, const Standard_Real Tolerance = 0.0);

  //! 检查线框是否在面上定义外边界
  //! 使用ShapeAnalysis::IsOuterBound进行分析
  //! 如果<APIMake>为True，则使用BRepAPI_MakeWire构建线框；如果为False（仅当边共享公共顶点时使用），则使用BRep_Builder构建线框
  Standard_EXPORT Standard_Boolean CheckOuterBound(const Standard_Boolean APIMake = Standard_True);

  //! 检测缺口
  Standard_EXPORT Standard_Boolean CheckNotchedEdges(const Standard_Integer num, Standard_Integer& shortNum, Standard_Real& param, const Standard_Real Tolerance = 0.0);

  //! 检查线框的参数面积是否小于精度。
  Standard_EXPORT Standard_Boolean CheckSmallArea(const TopoDS_Wire& theWire);

  //! 检查<shape>（线框或边）可以以何种方向连接到线框。
  //! 使用<SBWD>中的起始<preci>精度测试距离（紧密匹配），但如果给定的<prec>更大，则使用<prec>测试（粗略匹配）。
  //! 可通过MinDistance3d返回找到的最小距离
  //!
  //! 返回：如果状态为FAIL（见下文），则返回False
  //! 状态：
  //! DONE1 ：如果<shape>跟随<SBWD>，方向为正向（正常）
  //! DONE2 ：如果<shape>跟随<SBWD>，但需要反转
  //! DONE3 ：如果<shape>在<SBWD>之前，方向为正向
  //! DONE4 ：如果<shape>在<SBWD>之前，但需要反转
  //! FAIL1 ：如果<shape>既不是边也不是线框
  //! FAIL2 ：如果<shape>无法连接到<SBWD>
  //!
  //! DONE5 ：<shape>以正向更靠近<SBWD>的末端
  //! DONE6 ：<shape>以正向更靠近<SBWD>的始端
  //!
  //! 备注：状态DONE1-DONE4、FAIL1-FAIL2是基本状态，描述<shape>与<SBWD>的最近连接。
  //! 状态DONE5和DONE6是高级状态，用于分析<shape>应以何种方向（正向或反向）连接到<SBWD>：
  //! 对于<SBWD>的末端，如果DONE5为True，则<shape>应正向连接；否则应反向。
  //! 对于<SBWD>的始端，如果DONE6为True，则<shape>应正向连接；否则应反向。
  Standard_EXPORT Standard_Boolean CheckShapeConnect(const TopoDS_Shape& shape, const Standard_Real prec = 0.0);

  //! 与之前的CheckShapeConnect相同，但更高级。
  //! 返回<sbwd>的每个末端与<shape>的每个末端之间的距离。例如，<tailhead>存储<sbwd>的末端与<shape>的始端之间的距离
  //! 备注：第一个CheckShapeConnect方法调用此方法
  Standard_EXPORT Standard_Boolean CheckShapeConnect(Standard_Real& tailhead, Standard_Real& tailtail, Standard_Real& headtail, Standard_Real& headhead, const TopoDS_Shape& shape, const Standard_Real prec = 0.0);

  //! 检查线框上是否存在环，并返回作为环顶点的顶点（属于多对边的顶点）
  Standard_EXPORT Standard_Boolean CheckLoop(TopTools_IndexedMapOfShape& aMapLoopVertices, TopTools_DataMapOfShapeListOfShape& aMapVertexEdges, TopTools_MapOfShape& aMapSmallEdges, TopTools_MapOfShape& aMapSeemEdges);

  Standard_EXPORT Standard_Boolean CheckTail(const TopoDS_Edge& theEdge1, const TopoDS_Edge& theEdge2, const Standard_Real theMaxSine, const Standard_Real theMaxWidth, const Standard_Real theMaxTolerance, TopoDS_Edge& theEdge11, TopoDS_Edge& theEdge12, TopoDS_Edge& theEdge21, TopoDS_Edge& theEdge22);

  Standard_Boolean StatusOrder(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusConnected(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusEdgeCurves(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusDegenerated(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusClosed(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusSmall(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusSelfIntersection(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusLacking(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusGaps3d(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusGaps2d(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusCurveGaps(const ShapeExtend_Status Status) const;

  Standard_Boolean StatusLoop(const ShapeExtend_Status Status) const;

  //! 查询最后执行的“高级”检查程序的状态
  Standard_Boolean LastCheckStatus(const ShapeExtend_Status Status) const;

  //! 返回由CheckOrientation、CheckConnected、CheckContinuity3d、
  //! CheckVertex、CheckNewVertex计算的最后一个最小3D距离
  Standard_Real MinDistance3d() const;

  //! 返回由CheckContinuity2d计算的最后一个最小2D-UV距离
  Standard_Real MinDistance2d() const;

  //! 返回由CheckOrientation、CheckConnected、CheckContinuity3d、
  //! CheckVertex、CheckNewVertex、CheckSameParameter计算的最后一个最大3D距离
  Standard_Real MaxDistance3d() const;

  //! 返回由CheckContinuity2d计算的最后一个最大2D-UV距离
  Standard_Real MaxDistance2d() const;

  DEFINE_STANDARD_RTTIEXT(ShapeAnalysis_Wire, Standard_Transient)

protected:

  Handle(ShapeExtend_WireData) myWire; // 线框数据
  TopoDS_Face myFace; // 工作面
  Handle(ShapeAnalysis_Surface) mySurf; // 工作曲面
  Standard_Real myPrecision; // 精度
  Standard_Real myMin3d; // 最小3D距离
  Standard_Real myMin2d; // 最小2D距离
  Standard_Real myMax3d; // 最大3D距离
  Standard_Real myMax2d; // 最大2D距离
  Standard_Integer myStatusOrder; // 顺序检查状态
  Standard_Integer myStatusConnected; // 连接检查状态
  Standard_Integer myStatusEdgeCurves; // 边曲线检查状态
  Standard_Integer myStatusDegenerated; // 退化边检查状态
  Standard_Integer myStatusClosed; // 闭合检查状态
  Standard_Integer myStatusSmall; // 小边检查状态
  Standard_Integer myStatusSelfIntersection; // 自相交检查状态
  Standard_Integer myStatusLacking; // 缺失边检查状态
  Standard_Integer myStatusGaps3d; // 3D间隙检查状态
  Standard_Integer myStatusGaps2d; // 2D间隙检查状态
  Standard_Integer myStatusCurveGaps; // 曲线间隙检查状态
  Standard_Integer myStatusLoop; // 环检查状态
  Standard_Integer myStatus; // 最后检查状态

private:
};

#include <ShapeAnalysis_Wire.lxx>

#endif // _ShapeAnalysis_Wire_HeaderFile