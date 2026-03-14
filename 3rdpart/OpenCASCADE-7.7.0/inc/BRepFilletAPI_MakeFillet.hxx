#ifndef _BRepFilletAPI_MakeFillet_HeaderFile
#define _BRepFilletAPI_MakeFillet_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>
#include <Standard_Handle.hxx>

#include <ChFi3d_FilBuilder.hxx>
#include <TopTools_MapOfShape.hxx>
#include <BRepFilletAPI_LocalOperation.hxx>
#include <ChFi3d_FilletShape.hxx>
#include <Standard_Real.hxx>
#include <GeomAbs_Shape.hxx>
#include <TColgp_Array1OfPnt2d.hxx>
#include <Standard_Integer.hxx>
#include <TopTools_ListOfShape.hxx>
#include <ChFiDS_SecHArray1.hxx>
#include <ChFiDS_ErrorStatus.hxx>
class TopoDS_Shape;
class TopoDS_Edge;
class Law_Function;
class TopoDS_Vertex;
class TopOpeBRepBuild_HBuilder;
class Geom_Surface;

//! 描述在壳或实体的断裂边上构建圆角的功能。
//! MakeFillet对象提供以下功能框架：
//! - 用给定形状初始化构建算法
//! - 获取定义圆角的特征数据
//! - 构建圆角并生成结果形状
//! - 查看构建结果
class BRepFilletAPI_MakeFillet : public BRepFilletAPI_LocalOperation {
public:

  DEFINE_STANDARD_ALLOC

    //! 初始化圆角计算过程。
    //! <FShape>用于设置圆角曲面的类型。
    //! 默认值为ChFi3d_Rational（圆的经典NURBS表示）。
    //! ChFi3d_QuasiAngular对应圆的NURBS表示，其参数化方式与圆本身的参数化匹配。
    //! ChFi3d_Polynomial对应圆的多项式表示。
    Standard_EXPORT BRepFilletAPI_MakeFillet(const TopoDS_Shape& S, const ChFi3d_FilletShape FShape = ChFi3d_Rational);

  //! 设置计算参数（Tang：相切公差，Tesp：空间公差，T2d：二维公差，
  //! TApp3d：三维逼近公差，TolApp2d：二维逼近公差，Fleche：挠度公差）
  Standard_EXPORT void SetParams(const Standard_Real Tang, const Standard_Real Tesp, const Standard_Real T2d, const Standard_Real TApp3d, const Standard_Real TolApp2d, const Standard_Real Fleche);

  //! 修改连续性参数
  //! InternalContinuity用于生成具有Ci（i=0、1或2）连续性的圆角曲面。
  //! 默认情况下，InternalContinuity = GeomAbs_C1（一阶连续）。
  //! AngularTolerance是圆角与支撑面之间的G1（相切）公差。
  Standard_EXPORT void SetContinuity(const GeomAbs_Shape InternalContinuity, const Standard_Real AngularTolerance);

  //! 在构建器中添加圆角轮廓（构建相切边组成的轮廓）。
  //! 后续必须设置半径。
  Standard_EXPORT void Add(const TopoDS_Edge& E) Standard_OVERRIDE;

  //! 在构建器中添加圆角描述
  //! - 构建相切边组成的轮廓
  //! - 设置圆角半径
  Standard_EXPORT void Add(const Standard_Real Radius, const TopoDS_Edge& E);

  //! 在构建器中添加圆角描述
  //! - 构建相切边组成的轮廓
  //! - 设置沿脊线首末顶点间的线性半径变化规律
  Standard_EXPORT void Add(const Standard_Real R1, const Standard_Real R2, const TopoDS_Edge& E);

  //! 在构建器中添加圆角描述
  //! - 构建相切边组成的轮廓
  //! - 设置半径变化规律
  Standard_EXPORT void Add(const Handle(Law_Function)& L, const TopoDS_Edge& E);

  //! 在构建器中添加圆角描述
  //! - 构建相切边组成的轮廓
  //! - 设置通过数组UandR插值得到的半径变化规律：
  //!
  //! p2d.X() = 脊线上的相对参数 [0,1]
  //! p2d.Y() = 对应位置的半径值
  Standard_EXPORT void Add(const TColgp_Array1OfPnt2d& UandR, const TopoDS_Edge& E);

  //! 设置沿通过Add函数生成的索引为IC的轮廓的圆角参数
  //! （在本算法的内部数据结构中），其中Radius为圆角半径
  Standard_EXPORT void SetRadius(const Standard_Real Radius, const Standard_Integer IC, const Standard_Integer IinC);

  //! 设置沿通过Add函数生成的索引为IC的轮廓的圆角参数
  //! （在本算法的内部数据结构中），其中圆角半径沿
  //! 索引为IC的轮廓的首末顶点间按从R1到R2的线性规律变化
  Standard_EXPORT void SetRadius(const Standard_Real R1, const Standard_Real R2, const Standard_Integer IC, const Standard_Integer IinC);

  //! 设置沿通过Add函数生成的索引为IC的轮廓的圆角参数
  //! （在本算法的内部数据结构中），其中圆角半径沿
  //! 索引为IC的轮廓的首末顶点间按规律L变化
  Standard_EXPORT void SetRadius(const Handle(Law_Function)& L, const Standard_Integer IC, const Standard_Integer IinC);

  //! 设置沿通过Add函数生成的索引为IC的轮廓的圆角参数
  //! （在本算法的内部数据结构中），其中圆角半径沿
  //! 对数组UandR中给定的参数-半径对进行插值得到的规律变化，具体如下：
  //! - UandR中一点的X坐标定义轮廓上的相对参数（0到1之间）
  //! - UandR中一点的Y坐标给出对应位置的半径值
  //! 且半径沿索引为IC的轮廓的首末顶点间变化
  Standard_EXPORT void SetRadius(const TColgp_Array1OfPnt2d& UandR, const Standard_Integer IC, const Standard_Integer IinC);

  //! 清除本算法内部数据结构中索引为IC的轮廓上的半径信息。
  //! 可使用SetRadius函数重置该数据。
  //! 警告
  //! 若IC超出轮廓表范围，则不执行任何操作。
  Standard_EXPORT void ResetContour(const Standard_Integer IC) Standard_OVERRIDE;

  //! 若本算法内部数据结构中索引为IC的轮廓上的圆角半径为恒定值，则返回true
  //! 警告
  //! 若IC超出轮廓表范围，或E不属于索引为IC的轮廓，则返回false
  Standard_EXPORT Standard_Boolean IsConstant(const Standard_Integer IC);

  //! 返回本算法内部数据结构中索引为IC的轮廓上的圆角半径
  //! 警告
  //! - 仅当半径为恒定值时使用此函数
  //! - 若IC超出轮廓表范围，或E不属于索引为IC的轮廓，则返回-1.
  Standard_EXPORT Standard_Real Radius(const Standard_Integer IC);

  //! 若本算法内部数据结构中索引为IC的轮廓的边E上的圆角半径为恒定值，则返回true
  //! 警告
  //! 若IC超出轮廓表范围，或E不属于索引为IC的轮廓，则返回false
  Standard_EXPORT Standard_Boolean IsConstant(const Standard_Integer IC, const TopoDS_Edge& E);

  //! 返回本算法内部数据结构中索引为IC的轮廓的边E上的圆角半径
  //! 警告
  //! - 仅当半径为恒定值时使用此函数
  //! - 若IC超出轮廓表范围，或E不属于索引为IC的轮廓，则返回-1
  Standard_EXPORT Standard_Real Radius(const Standard_Integer IC, const TopoDS_Edge& E);

  //! 将Radius指定为边E上的圆角半径
  Standard_EXPORT void SetRadius(const Standard_Real Radius, const Standard_Integer IC, const TopoDS_Edge& E);

  //! 将Radius指定为顶点V处的圆角半径（用于控制顶点附近的圆角过渡）
  Standard_EXPORT void SetRadius(const Standard_Real Radius, const Standard_Integer IC, const TopoDS_Vertex& V);

  //! 获取索引为IC的轮廓的边E上的参数范围（F为起始参数，L为终止参数）
  //! 成功获取则返回true，否则返回false
  Standard_EXPORT Standard_Boolean GetBounds(const Standard_Integer IC, const TopoDS_Edge& E, Standard_Real& F, Standard_Real& L);

  //! 获取索引为IC的轮廓的边E上的半径变化规律
  Standard_EXPORT Handle(Law_Function) GetLaw(const Standard_Integer IC, const TopoDS_Edge& E);

  //! 为索引为IC的轮廓的边E设置半径变化规律L
  Standard_EXPORT void SetLaw(const Standard_Integer IC, const TopoDS_Edge& E, const Handle(Law_Function)& L);

  //! 设置本算法构建的圆角曲面类型为FShape
  Standard_EXPORT void SetFilletShape(const ChFi3d_FilletShape FShape);

  //! 返回本算法构建的圆角曲面类型
  Standard_EXPORT ChFi3d_FilletShape GetFilletShape() const;

  //! 返回本算法内部数据结构中通过Add函数生成的轮廓数量
  Standard_EXPORT Standard_Integer NbContours() const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中包含形状的边E的轮廓索引
  //! 若边E不属于任何轮廓，则返回0
  //! 警告
  //! 若使用Remove函数从本算法内部数据结构中移除某个轮廓，此索引可能会改变
  Standard_EXPORT Standard_Integer Contour(const TopoDS_Edge& E) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为I的轮廓所包含的边数量
  //! 警告
  //! 若I超出轮廓表范围，则返回0
  Standard_EXPORT Standard_Integer NbEdges(const Standard_Integer I) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为I的轮廓中索引为J的边
  //! 警告
  //! 若出现以下情况，返回空形状：
  //! - I超出轮廓表范围
  //! - J超出索引为I的轮廓的边表范围
  Standard_EXPORT const TopoDS_Edge& Edge(const Standard_Integer I, const Standard_Integer J) const Standard_OVERRIDE;

  //! 移除本算法内部数据结构中包含形状的边E的轮廓
  //! 警告
  //! 若边E不属于本算法内部数据结构中的任何轮廓，则不执行任何操作
  Standard_EXPORT void Remove(const TopoDS_Edge& E) Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为IC的轮廓长度
  //! 警告
  //! 若IC超出轮廓表范围，则返回-1.
  Standard_EXPORT Standard_Real Length(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为IC的轮廓的第一个顶点
  //! 警告
  //! 若IC超出轮廓表范围，则返回空形状
  Standard_EXPORT TopoDS_Vertex FirstVertex(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为IC的轮廓的最后一个顶点
  //! 警告
  //! 若IC超出轮廓表范围，则返回空形状
  Standard_EXPORT TopoDS_Vertex LastVertex(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为IC的轮廓上顶点V的曲线坐标（弧长参数）
  //! 警告
  //! 若出现以下情况，返回-1.：
  //! - IC超出轮廓表范围
  //! - V不在索引为IC的轮廓上
  Standard_EXPORT Standard_Real Abscissa(const Standard_Integer IC, const TopoDS_Vertex& V) const Standard_OVERRIDE;

  //! 返回本算法内部数据结构中索引为IC的轮廓上顶点V的相对曲线坐标（0到1之间）
  //! 警告
  //! 若出现以下情况，返回-1.：
  //! - IC超出轮廓表范围
  //! - V不在索引为IC的轮廓上
  Standard_EXPORT Standard_Real RelativeAbscissa(const Standard_Integer IC, const TopoDS_Vertex& V) const Standard_OVERRIDE;

  //! 若本算法内部数据结构中索引为IC的轮廓是闭合的且在闭合点处相切，则返回true
  //! 警告
  //! 若IC超出轮廓表范围，则返回false
  Standard_EXPORT Standard_Boolean ClosedAndTangent(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 若本算法内部数据结构中索引为IC的轮廓是闭合的，则返回true
  //! 警告
  //! 若IC超出轮廓表范围，则返回false
  Standard_EXPORT Standard_Boolean Closed(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 在本算法内部数据结构中的所有轮廓上构建圆角并生成结果形状。
  //! 可使用IsDone函数验证圆角形状是否已成功构建，使用Shape函数获取圆角形状。
  //! 警告
  //! 圆角构建涉及高度复杂的算法，因此在某些情况下可能会失败，例如：
  //! 定义圆角半径的数据与初始形状的几何结构不兼容。
  //! 算法不会进行初始错误分析，错误仅在构建阶段显现。
  //! 此外，当前版本不支持以下情况：
  //! - 轮廓端点是形状的4个或更多边的交点
  //! - 圆角与限制轮廓的面的交线未完全包含在该面内
  Standard_EXPORT virtual void Build(const Message_ProgressRange& theRange = Message_ProgressRange()) Standard_OVERRIDE;

  //! 重新初始化本算法，取消Build函数的执行效果
  //! 此函数允许修改轮廓和圆角参数后重新构建形状
  Standard_EXPORT void Reset() Standard_OVERRIDE;

  //! 返回内部拓扑构建器
  Standard_EXPORT Handle(TopOpeBRepBuild_HBuilder) Builder() const;

  //! 返回从形状<EorV>（边或顶点）生成的所有形状列表
  Standard_EXPORT virtual const TopTools_ListOfShape& Generated(const TopoDS_Shape& EorV) Standard_OVERRIDE;

  //! 返回从形状<F>（面）修改得到的所有形状列表
  Standard_EXPORT virtual const TopTools_ListOfShape& Modified(const TopoDS_Shape& F) Standard_OVERRIDE;

  //! 判断形状<F>（面）是否被删除
  Standard_EXPORT virtual Standard_Boolean IsDeleted(const TopoDS_Shape& F) Standard_OVERRIDE;

  //! 返回形状创建后生成的曲面数量
  Standard_EXPORT Standard_Integer NbSurfaces() const;

  //! 返回为第<I>个曲面创建的所有新面
  Standard_EXPORT const TopTools_ListOfShape& NewFaces(const Standard_Integer I);

  //! 模拟索引为IC的轮廓的圆角构建过程（用于预览或调试）
  Standard_EXPORT void Simulate(const Standard_Integer IC) Standard_OVERRIDE;

  //! 返回索引为IC的轮廓上构建的曲面数量
  Standard_EXPORT Standard_Integer NbSurf(const Standard_Integer IC) const Standard_OVERRIDE;

  //! 返回索引为IC的轮廓上第<IS>个曲面的截面数据
  Standard_EXPORT Handle(ChFiDS_SecHArray1) Sect(const Standard_Integer IC, const Standard_Integer IS) const Standard_OVERRIDE;

  //! 返回圆角计算失败的轮廓数量
  Standard_EXPORT Standard_Integer NbFaultyContours() const;

  //! 对于[1..NbFaultyContours]范围内的每个I，返回圆角计算失败的轮廓索引IC
  //! 可通过NbEdges(IC)获取该轮廓的边数量
  //! 可通过Edge(IC,ie)获取该轮廓的第ie条边
  Standard_EXPORT Standard_Integer FaultyContour(const Standard_Integer I) const;

  //! 返回在索引为IC的轮廓上已成功计算的曲面数量
  Standard_EXPORT Standard_Integer NbComputedSurfaces(const Standard_Integer IC) const;

  //! 返回索引为IC的轮廓上第<IS>个已计算的曲面
  Standard_EXPORT Handle(Geom_Surface) ComputedSurface(const Standard_Integer IC, const Standard_Integer IS) const;

  //! 返回计算失败的顶点数量
  Standard_EXPORT Standard_Integer NbFaultyVertices() const;

  //! 返回第<IV>个计算失败的顶点
  Standard_EXPORT TopoDS_Vertex FaultyVertex(const Standard_Integer IV) const;

  //! 若已计算出部分结果（即使存在错误），则返回true
  //! 若角落填充失败，会返回带有孔洞的形状
  Standard_EXPORT Standard_Boolean HasResult() const;

  //! 若HasResult()返回true，则返回部分构建结果
  Standard_EXPORT TopoDS_Shape BadShape() const;

  //! 返回索引为IC的轮廓在计算出错时的状态：
  //! ChFiDS_Ok：计算正常
  //! ChFiDS_StartsolFailure：计算无法启动（可能因半径过大）
  //! ChFiDS_TwistedSurface：因曲面扭曲导致计算失败
  //! ChFiDS_WalkingFailure：路径搜索（Walking）过程出错
  //! ChFiDS_Error：其他未分类错误
  Standard_EXPORT ChFiDS_ErrorStatus StripeStatus(const Standard_Integer IC) const;

protected:

private:

  ChFi3d_FilBuilder myBuilder;       // 内部圆角构建器
  TopTools_MapOfShape myMap;         // 形状映射表（用于跟踪形状关系）
};

#endif // _BRepFilletAPI_MakeFillet_HeaderFile