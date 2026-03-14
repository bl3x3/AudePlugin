#ifndef _BRepTools_HeaderFile
#define _BRepTools_HeaderFile

#include <TopTools_FormatVersion.hxx>
#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <Standard_Real.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <Standard_OStream.hxx>
#include <Standard_IStream.hxx>
#include <Message_ProgressRange.hxx>
#include <TopTools_ListOfShape.hxx>

// 前向声明类
class TopoDS_Face;
class TopoDS_Wire;
class TopoDS_Edge;
class Bnd_Box2d;
class TopoDS_Vertex;
class TopoDS_Shell;
class TopoDS_Solid;
class TopoDS_CompSolid;
class TopoDS_Compound;
class TopoDS_Shape;
class BRep_Builder;
class Geom_Curve;
class Geom2d_Curve;
class Geom_Surface;
class OSD_FileSystem;


//! BRepTools 包提供了用于 BRep 数据结构的实用工具。
//!
//! * WireExplorer：一种按边的顺序探索线框拓扑结构的工具。
//!
//! * ShapeSet：用于转储、写入和读取的工具。
//!
//! * UVBounds：用于计算面、线框或边在面的参数空间中的边界极限的方法。
//!
//! * Update：当创建了拓扑结构时调用的方法，用于计算所有缺失的数据。
//!
//! * UpdateFaceUVPoints：用于更新存储在面上的边的 UV 点的方法。
//!
//! * Compare：用于比较两个顶点的方法。
//!
//! * Compare：用于比较两条边的方法。
//!
//! * OuterWire：一种用于查找面的外环线框的方法。
//!
//! * Map3DEdges：一种用于映射形状的所有 3D 边的方法。
//!
//! * Dump：一种用于转储 BRep 对象的方法。
class BRepTools {
public:

  // 定义标准内存分配宏
  DEFINE_STANDARD_ALLOC


    //! 在 UMin、UMax、VMin、VMax 中返回面 F 在参数空间中的边界值。
    Standard_EXPORT static void UVBounds(const TopoDS_Face& F, Standard_Real& UMin, Standard_Real& UMax, Standard_Real& VMin, Standard_Real& VMax);

  //! 在 UMin、UMax、VMin、VMax 中返回线框 W 在面 F 的参数空间中的边界值。
  Standard_EXPORT static void UVBounds(const TopoDS_Face& F, const TopoDS_Wire& W, Standard_Real& UMin, Standard_Real& UMax, Standard_Real& VMin, Standard_Real& VMax);

  //! 在 UMin、UMax、VMin、VMax 中返回边 E 在面 F 的参数空间中的边界值。
  Standard_EXPORT static void UVBounds(const TopoDS_Face& F, const TopoDS_Edge& E, Standard_Real& UMin, Standard_Real& UMax, Standard_Real& VMin, Standard_Real& VMax);

  //! 将面 F 在参数空间中的边界值添加到二维包围盒 B 中。
  Standard_EXPORT static void AddUVBounds(const TopoDS_Face& F, Bnd_Box2d& B);

  //! 将线框 W 在面 F 的参数空间中的边界值添加到二维包围盒 B 中。
  Standard_EXPORT static void AddUVBounds(const TopoDS_Face& F, const TopoDS_Wire& W, Bnd_Box2d& B);

  //! 将边 E 在面 F 的参数空间中的边界值添加到二维包围盒 B 中。
  Standard_EXPORT static void AddUVBounds(const TopoDS_Face& F, const TopoDS_Edge& E, Bnd_Box2d& B);

  //! 更新一个顶点（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_Vertex& V);

  //! 更新一条边，计算二维包围盒。
  Standard_EXPORT static void Update(const TopoDS_Edge& E);

  //! 更新一个线框（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_Wire& W);

  //! 更新一个面，更新 UV 点。
  Standard_EXPORT static void Update(const TopoDS_Face& F);

  //! 更新一个壳（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_Shell& S);

  //! 更新一个实体（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_Solid& S);

  //! 更新一个组合实体（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_CompSolid& C);

  //! 更新一个复合对象（不执行任何操作）
  Standard_EXPORT static void Update(const TopoDS_Compound& C);

  //! 更新一个形状，调用相应的更新方法。
  Standard_EXPORT static void Update(const TopoDS_Shape& S);

  //! 对于面 <F> 的每条边，将 UV 点重置为边在面上的参数曲线的边界点。
  Standard_EXPORT static void UpdateFaceUVPoints(const TopoDS_Face& theF);

  //! 移除形状的所有缓存多边形表示，
  //! 即 <S> 的面的三角剖分以及三角剖分上的多边形和边的 3D 多边形。
  //! 如果多边形表示是形状唯一可用的表示（形状没有几何信息），则不会移除它。
  //! @param theShape  [in] 要清理的形状
  //! @param theForce  [in] 允许从形状中移除所有多边形表示，
  //!                       包括给定形状的面无关的三角剖分上的多边形。
  Standard_EXPORT static void Clean(const TopoDS_Shape& theShape, const Standard_Boolean theForce = Standard_False);

  //! 从形状的所有边和面中移除几何信息（曲线和曲面）
  Standard_EXPORT static void CleanGeometry(const TopoDS_Shape& theShape);

  //! 移除 <S> 的边的所有参数曲线（pcurve），
  //! 这些参数曲线引用的曲面不属于 <S> 的任何面
  Standard_EXPORT static void RemoveUnusedPCurves(const TopoDS_Shape& S);

public:

  //! 验证形状中的每个面是否都有一个三角剖分，其挠度小于或等于指定的挠度，
  //! 并且边在该三角剖分上有离散化。
  //! @param theShape   [in] 要验证的形状
  //! @param theLinDefl [in] 最大允许线性挠度
  //! @param theToCheckFreeEdges [in] 如果为 TRUE，则要求自由边具有 3D 多边形
  //! @return 如果输入形状包含没有三角剖分的面，
  //!               或者三角剖分的挠度比指定的更差（更大），
  //!               或者形状中的边在三角剖分上缺少多边形
  //!               或者形状中的自由边缺少 3D 多边形，则返回 FALSE
  Standard_EXPORT static Standard_Boolean Triangulation(const TopoDS_Shape& theShape,
    const Standard_Real theLinDefl,
    const Standard_Boolean theToCheckFreeEdges = Standard_False);

  //! 使用指定的共享输入文件系统，从一些延迟存储中为形状的每个面加载三角剖分数据
  //! @param theShape            [in] 要加载三角剖分的形状
  //! @param theTriangulationIdx [in] 定义应加载哪个三角剖分的索引。从 0 开始。
  //!        -1 用于特定情况，以加载当前已激活的三角剖分。
  //!        如果某个面不包含此索引的三角剖分，则不会为其加载任何内容。
  //!        如果索引为无效负数，将抛出异常
  //! @param theToSetAsActive    [in] 加载后激活三角剖分的标志
  //! @param theFileSystem       [in] 共享文件系统
  //! @return 如果至少加载了一个三角剖分，则返回 TRUE。
  Standard_EXPORT static Standard_Boolean LoadTriangulation(const TopoDS_Shape& theShape,
    const Standard_Integer theTriangulationIdx = -1,
    const Standard_Boolean theToSetAsActive = Standard_False,
    const Handle(OSD_FileSystem)& theFileSystem = Handle(OSD_FileSystem)());

  //! 如果存在延迟存储以便稍后加载，则释放形状的每个面的三角剖分数据
  //! @param theShape            [in] 要卸载三角剖分的形状
  //! @param theTriangulationIdx [in] 定义应卸载哪个三角剖分的索引。从 0 开始。
  //!        -1 用于特定情况，以卸载当前已激活的三角剖分。
  //!        如果某个面不包含此索引的三角剖分，则不会为其卸载任何内容。
  //!        如果索引为无效负数，将抛出异常
  //! @return 如果至少卸载了一个三角剖分，则返回 TRUE。
  Standard_EXPORT static Standard_Boolean UnloadTriangulation(const TopoDS_Shape& theShape,
    const Standard_Integer theTriangulationIdx = -1);

  //! 使用指定的共享输入文件系统，从一些延迟存储中为形状的每个面激活三角剖分数据
  //! @param theShape              [in] 要激活三角剖分的形状
  //! @param theTriangulationIdx   [in] 定义应激活哪个三角剖分的索引。从 0 开始。
  //!        如果索引为无效负数，将抛出异常
  //! @param theToActivateStrictly [in] 严格激活具有定义的 theTriangulationIdx 索引的三角剖分的标志。
  //!        如果为 TRUE，并且某个面不包含此索引的三角剖分，则不会更改其激活的三角剖分。否则，将激活最后一个可用的三角剖分。
  //! @return 如果至少有一个激活的三角剖分被更改，则返回 TRUE。
  Standard_EXPORT static Standard_Boolean ActivateTriangulation(const TopoDS_Shape& theShape,
    const Standard_Integer theTriangulationIdx,
    const Standard_Boolean theToActivateStrictly = false);

  //! 使用指定的共享输入文件系统，从一些延迟存储中为形状的每个面加载所有可用的三角剖分
  //! @param theShape      [in] 要加载三角剖分的形状
  //! @param theFileSystem [in] 共享文件系统
  //! @return 如果至少加载了一个三角剖分，则返回 TRUE。
  Standard_EXPORT static Standard_Boolean LoadAllTriangulations(const TopoDS_Shape& theShape,
    const Handle(OSD_FileSystem)& theFileSystem = Handle(OSD_FileSystem)());

  //! 如果存在延迟存储以便稍后加载，则释放形状的每个面的所有可用三角剖分
  //! @param theShape      [in] 要卸载三角剖分的形状
  //! @return 如果至少卸载了一个三角剖分，则返回 TRUE。
  Standard_EXPORT static Standard_Boolean UnloadAllTriangulations(const TopoDS_Shape& theShape);

public:

  //! 如果两个顶点之间的距离小于它们的容差，则返回 True。
  Standard_EXPORT static Standard_Boolean Compare(const TopoDS_Vertex& V1, const TopoDS_Vertex& V2);

  //! 如果两条边之间的距离小于它们的容差，则返回 True。
  Standard_EXPORT static Standard_Boolean Compare(const TopoDS_Edge& E1, const TopoDS_Edge& E2);

  //! 返回 <F> 的最外面的线框。如果 <F> 没有线框，则返回一个空线框。
  Standard_EXPORT static TopoDS_Wire OuterWire(const TopoDS_Face& F);

  //! 将 <S> 的所有 3D 拓扑边存储在映射 <M> 中。
  Standard_EXPORT static void Map3DEdges(const TopoDS_Shape& S, TopTools_IndexedMapOfShape& M);

  //! 在调用 BRep_Tool::IsClosed 之前，验证边 <E> 是否在面 <F> 上被找到两次。
  Standard_EXPORT static Standard_Boolean IsReallyClosed(const TopoDS_Edge& E, const TopoDS_Face& F);

  //! 检测面在 U 和 V 方向上的封闭性
  Standard_EXPORT static void DetectClosedness(const TopoDS_Face& theFace,
    Standard_Boolean& theUclosed,
    Standard_Boolean& theVclosed);

  //! 将 <Sh> 的拓扑结构和几何信息转储到流 <S> 上。
  Standard_EXPORT static void Dump(const TopoDS_Shape& Sh, Standard_OStream& S);

  //! 以 ASCII 格式 TopTools_FormatVersion_VERSION_1 将形状写入流中。
  //! 此别名写入包含三角剖分数据的形状。
  //! @param theShape [in]       要写入的形状
  //! @param theStream [in][out] 要将形状输出到的流
  //! @param theRange            要填充的进度指示器范围
  static void Write(const TopoDS_Shape& theShape,
    Standard_OStream& theStream,
    const Message_ProgressRange& theProgress = Message_ProgressRange()) {
    Write(theShape, theStream, Standard_True, Standard_False,
      TopTools_FormatVersion_CURRENT, theProgress);
  }

  //! 以指定版本的 ASCII 格式将形状写入流中。
  //! @param theShape [in]         要写入的形状
  //! @param theStream [in][out]   要将形状输出到的流
  //! @param theWithTriangles [in] 标志，指定是否保存带有（TRUE）或不带有（FALSE）三角形的形状；
  //!                              对仅三角剖分的几何形状无效
  //! @param theWithNormals [in]   标志，指定是否保存带有（TRUE）或不带有（FALSE）法向量的三角剖分；
  //!                              对仅三角剖分的几何形状无效
  //! @param theVersion [in]       TopTools 格式版本
  //! @param theProgress 要填充的进度指示器范围
  Standard_EXPORT static void Write(const TopoDS_Shape& theShape,
    Standard_OStream& theStream,
    const Standard_Boolean theWithTriangles,
    const Standard_Boolean theWithNormals,
    const TopTools_FormatVersion theVersion,
    const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! 从 <S> 读取一个形状并将其返回在 <Sh> 中。
  //! <B> 用于构建该形状。
  Standard_EXPORT static void Read(TopoDS_Shape& Sh, Standard_IStream& S, const BRep_Builder& B,
    const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! 以 ASCII 格式 TopTools_FormatVersion_VERSION_1 将形状写入文件中。
  //! 此别名写入包含三角剖分数据的形状。
  //! @param theShape [in] 要写入的形状
  //! @param theFile [in]  要将形状输出到的文件路径
  //! @param theProgress 要填充的进度指示器范围
  static Standard_Boolean Write(const TopoDS_Shape& theShape,
    const Standard_CString theFile,
    const Message_ProgressRange& theProgress = Message_ProgressRange()) {
    return Write(theShape, theFile, Standard_True, Standard_False,
      TopTools_FormatVersion_CURRENT, theProgress);
  }

  //! 以指定版本的 ASCII 格式将形状写入文件中。
  //! @param theShape [in]         要写入的形状
  //! @param theFile [in]          要将形状输出到的文件路径
  //! @param theWithTriangles [in] 标志，指定是否保存带有（TRUE）或不带有（FALSE）三角形的形状；
  //!                              对仅三角剖分的几何形状无效
  //! @param theWithNormals [in]   标志，指定是否保存带有（TRUE）或不带有（FALSE）法向量的三角剖分；
  //!                              对仅三角剖分的几何形状无效
  //! @param theVersion [in]       TopTools 格式版本
  //! @param theProgress 要填充的进度指示器范围
  Standard_EXPORT static Standard_Boolean Write(const TopoDS_Shape& theShape,
    const Standard_CString theFile,
    const Standard_Boolean theWithTriangles,
    const Standard_Boolean theWithNormals,
    const TopTools_FormatVersion theVersion,
    const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! 从 <File> 读取一个形状，将其返回在 <Sh> 中。
  //! <B> 用于构建该形状。
  Standard_EXPORT static Standard_Boolean Read(TopoDS_Shape& Sh, const Standard_CString File,
    const BRep_Builder& B,
    const Message_ProgressRange& theProgress = Message_ProgressRange());
  //! 评估边 <theE> 的实际公差。
  //! <theC3d>、<theC2d>、<theS>、<theF>、<theL> 分别为
  //! 边的 3D 曲线、边在曲面 <theS> 上的 2D 曲线以及边的范围
  //! 如果计算出的公差大于当前边的公差，则更新该边。
  //! 此方法返回边的实际公差
  Standard_EXPORT static Standard_Real EvalAndUpdateTol(const TopoDS_Edge& theE,
    const Handle(Geom_Curve)& theC3d,
    const Handle(Geom2d_Curve) theC2d,
    const Handle(Geom_Surface)& theS,
    const Standard_Real theF,
    const Standard_Real theL);

  //! 返回 <Edge> 的方向与它所在的 <Face> 中的线框方向的累积结果
  Standard_EXPORT static TopAbs_Orientation OriEdgeInFace(const TopoDS_Edge& theEdge,
    const TopoDS_Face& theFace);

  //! 从形状中移除内部子形状。
  //! 对内部状态的检查基于子形状的方向，不进行分类操作。
  //! 在移除内部子形状之前，算法会检查这种移除操作是否会破坏子形状之间的拓扑连接性。
  //! 如果标志 <theForce> 设置为 true，则禁用连接性检查，并清除给定形状中所有具有内部方向的子形状。
  Standard_EXPORT static void RemoveInternals(TopoDS_Shape& theS,
    const Standard_Boolean theForce = Standard_False);

  //! 根据以下准则检查形状的所有位置：
  //! aTrsf.IsNegative() || (Abs(Abs(aTrsf.ScaleFactor()) - 1.) > TopLoc_Location::ScalePrec())
  //! 所有具有此类位置的子形状都会被放入列表 theProblemShapes 中
  Standard_EXPORT static void CheckLocations(const TopoDS_Shape& theS,
    TopTools_ListOfShape& theProblemShapes);
};

#endif // _BRepTools_HeaderFile
