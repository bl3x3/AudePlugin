#ifndef _BRepBuilderAPI_FastSewing_HeaderFile
#define _BRepBuilderAPI_FastSewing_HeaderFile

#include <Standard_Transient.hxx>
#include <BRep_Builder.hxx>

#include <NCollection_List.hxx>
#include <NCollection_Sequence.hxx>
#include <NCollection_Vector.hxx>
#include <NCollection_CellFilter.hxx>

#include <TopoDS_Edge.hxx>
#include <TopoDS_Face.hxx>
#include <TopoDS_Vertex.hxx>
#include <TopoDS_Wire.hxx>

//! 该类用于对曲面（面）进行快速缝合。它假定所有曲面都是有限的，并且自然地由其边界所限制。
//! 此外，它假定拼接在一起的曲面沿公共边界具有相同的参数化，因此不会执行耗时的边的SameParameter属性检查。
//!
//! 要进行缝合，请按以下步骤使用此函数：
//! - 设置公差值（默认公差为1.E - 06）
//! - 添加所有必要的曲面（面）
//! - 检查添加是否正确完成的状态。
//! - 计算 -> Perform
//! - 如果有错误，获取错误状态
//! - 获取结果形状
class BRepBuilderAPI_FastSewing : public Standard_Transient {
public:
  typedef unsigned int FS_VARStatuses;

  //! 结果状态的枚举
  //注意!!! 如果你添加新的状态，请在GetStatuses()方法中对其进行描述
  enum FS_Statuses {
    FS_OK = 0x00000000,  // 正常
    FS_Degenerated = 0x00000001,  // 退化
    FS_FindVertexError = 0x00000002,  // 查找顶点错误
    FS_FindEdgeError = 0x00000004,  // 查找边错误
    FS_FaceWithNullSurface = 0x00000008,  // 带有空曲面的面
    FS_NotNaturalBoundsFace = 0x00000010,  // 非自然边界的面
    FS_InfiniteSurface = 0x00000020,  // 无限曲面
    FS_EmptyInput = 0x00000040,  // 输入为空
    FS_Exception = 0x00000080  // 异常
  };

  //! 创建一个具有连通性公差的对象
  Standard_EXPORT BRepBuilderAPI_FastSewing(const Standard_Real theTolerance = 1.0e-06);

  //! 添加一个形状的面
  Standard_EXPORT Standard_Boolean Add(const TopoDS_Shape& theShape);

  //! 添加一个曲面
  Standard_EXPORT Standard_Boolean Add(const Handle(Geom_Surface)& theSurface);

  //! 计算结果形状
  Standard_EXPORT void Perform(void);

  //! 设置公差
  void SetTolerance(const Standard_Real theToler) {
    myTolerance = theToler;
  }

  //! 返回公差
  Standard_Real GetTolerance() const {
    return myTolerance;
  }

  //! 返回结果形状
  const TopoDS_Shape& GetResult() const {
    return myResShape;
  }

  //! 返回状态列表。如果theOS不为0，则打印消息
  Standard_EXPORT FS_VARStatuses GetStatuses(Standard_OStream* const theOS = 0);

  DEFINE_STANDARD_RTTIEXT(BRepBuilderAPI_FastSewing, Standard_Transient)

protected:
  class NodeInspector;

  //! 查找顶点
  Standard_EXPORT void FindVertexes(const Standard_Integer theSurfID,
    NCollection_CellFilter<NodeInspector>& theCells);
  //! 查找边
  Standard_EXPORT void FindEdges(const Standard_Integer theSurfID);
  //! 更新边的信息
  Standard_EXPORT void UpdateEdgeInfo(const Standard_Integer theIDPrevVertex,
    const Standard_Integer theIDCurrVertex,
    const Standard_Integer theFaceID,
    const Standard_Integer theIDCurvOnFace);
  //! 创建新的边
  Standard_EXPORT void CreateNewEdge(const Standard_Integer theIDPrevVertex,
    const Standard_Integer theIDCurrVertex,
    const Standard_Integer theFaceID,
    const Standard_Integer theIDCurvOnFace);

  //! 计算三维范围
  Standard_EXPORT Standard_Real Compute3DRange();

  //! 设置状态。返回所设置状态的数值
  FS_VARStatuses SetStatus(FS_Statuses theStatus) {
    const FS_VARStatuses aStatusID = (FS_VARStatuses)(theStatus);
    myStatusList |= aStatusID;
    return aStatusID;
  }

  class FS_Edge;

  // 类FS_Vertex、FS_Face和FS_Edge保存有关结果成员之间关系的信息（例如，哪些面共享这个顶点？等等）

  //! 对应于一个顶点的结构体
  struct FS_Vertex {
  public:
    FS_Vertex() : myID(-1) {};

    //! 创建拓扑成员（顶点）
    void CreateTopologicalVertex(const Standard_Real theToler) {
      BRep_Builder aBuilder;
      aBuilder.MakeVertex(myTopoVert, myPnt, theToler);
    }

    //! 该顶点的几何点
    gp_Pnt myPnt;
    TopoDS_Vertex myTopoVert;

    //! 共享此顶点的面和边的列表
    NCollection_List<Standard_Integer> myFaces;
    NCollection_List<Standard_Integer> myEdges;

    //! 标识此顶点在BRepBuilderAPI_FastSewing::myVertexVec列表中的位置
    Standard_Integer myID;
  };

  //! 对应于一个面的结构体
  struct FS_Face {
    FS_Face() : myID(-1) {
      for (Standard_Integer i = 0; i < 4; i++) {
        myVertices[i] = -1;
        myEdges[i] = -1;
      }
    };
    //! 创建拓扑成员（线框和面）
    void CreateTopologicalWire(const NCollection_Vector<FS_Edge>& theEdgeVec,
      const Standard_Real theToler);
    void CreateTopologicalFace();

    //! 设置顶点
    void SetVertex(const Standard_Integer thePlaceID, const Standard_Integer theVertID) {
      Standard_RangeError_Raise_if((thePlaceID < 0) || (thePlaceID > 3),
        "FS_Face::SetVertex(): 超出范围");

      myVertices[thePlaceID] = theVertID;
    }

    //! 设置边
    void SetEdge(const Standard_Integer thePlaceID, const Standard_Integer theEdgeID) {
      Standard_RangeError_Raise_if((thePlaceID < 0) || (thePlaceID > 3),
        "FS_Face::SetEdge(): 超出范围");

      myEdges[thePlaceID] = theEdgeID;
    }

    TopoDS_Face mySrcFace;
    TopoDS_Wire myWire;
    TopoDS_Face myRetFace;

    //! myEdges[i] 是myEdgeVec中边的编号
    //! (i==0) <-> (V=Vf); (i==1) <-> (U=Ul);
    //! (i==2) <-> (V=Vl); (i==3) <-> (U=Uf)
    Standard_Integer myEdges[4];
    //! myVertices[i] 是myEdges[i]的起始点
    Standard_Integer myVertices[4];

    //! 标识此面在BRepBuilderAPI_FastSewing::myFaceVec列表中的位置
    Standard_Integer myID;
  };

  //! 对应于一条边的类
  class FS_Edge {
  public:
    FS_Edge() : myID(-1) {
      myVertices[0] = -1;
      myVertices[1] = -1;
    }

    FS_Edge(const Standard_Integer theIDVert1, const Standard_Integer theIDVert2) : myID(-1) {
      myVertices[0] = theIDVert1;
      myVertices[1] = theIDVert2;
    };

    //! 创建拓扑成员（TopoDS_Edge）
    void CreateTopologicalEdge(const NCollection_Vector<FS_Vertex>& theVertexVec,
      const NCollection_Vector<FS_Face>& theFaceVec,
      const Standard_Real theTol);

    //! 设置顶点
    void SetVertex(const Standard_Integer thePlaceID, const Standard_Integer theVertID) {
      Standard_RangeError_Raise_if((thePlaceID < 0) || (thePlaceID > 1),
        "FS_Face::SetVertex(): 超出范围");

      myVertices[thePlaceID] = theVertID;
    }

    //! 检查边是否退化
    Standard_Boolean IsDegenerated() const {
      return (myVertices[0] == myVertices[1]);
    }

    //! 与此边共享的面的列表
    //! 值是此形状在myFaceVec数组中的索引
    NCollection_Sequence<Standard_Integer> myFaces;

    //! 标识此边在BRepBuilderAPI_FastSewing::myEdgeVec列表中的位置
    Standard_Integer myID;

    TopoDS_Edge myTopoEdge;
  private:
    //! 顶点在myVertexVec数组中的索引
    Standard_Integer myVertices[2];
  };

  //! 此检查器将找到距离给定点最近且不超过给定公差的节点
  class NodeInspector : public NCollection_CellFilter_InspectorXYZ {
  public:
    typedef Standard_Integer Target;

    NodeInspector(const NCollection_Vector<FS_Vertex>& theVec,
      const gp_Pnt& thePnt, const Standard_Real theTol);

    Standard_EXPORT NCollection_CellFilter_Action Inspect(const Target theId);

    Target GetResult() {
      return myResID;
    }

  private:
    NodeInspector& operator = (const NodeInspector&);
    const NCollection_Vector<FS_Vertex>& myVecOfVertexes;
    gp_Pnt myPoint;
    Standard_Real mySQToler;
    Target myResID;
    Standard_Boolean myIsFindingEnable;
  };
private:
  TopoDS_Shape myResShape;

  // myFaceVec、myVertexVec和myEdgeVec列表仅填充一次!!!!!

  //! 面的向量
  NCollection_Vector<FS_Face> myFaceVec;
  //! 顶点的向量
  NCollection_Vector<FS_Vertex> myVertexVec;
  //! 边的向量
  NCollection_Vector<FS_Edge> myEdgeVec;

  //! 公差
  Standard_Real myTolerance;

  //! 计算状态的位
  FS_VARStatuses myStatusList;
};

DEFINE_STANDARD_HANDLE(BRepBuilderAPI_FastSewing, Standard_Transient)

#endif // _BRepBuilderAPI_FastSewing_HeaderFile