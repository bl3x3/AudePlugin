#ifndef _BRepBuilderAPI_Sewing_HeaderFile
#define _BRepBuilderAPI_Sewing_HeaderFile

#include <Standard.hxx>
#include <Standard_Type.hxx>

#include <TopTools_IndexedDataMapOfShapeShape.hxx>
#include <TopoDS_Shape.hxx>
#include <TopTools_IndexedMapOfShape.hxx>
#include <TopTools_IndexedDataMapOfShapeListOfShape.hxx>
#include <TopTools_DataMapOfShapeShape.hxx>
#include <Standard_Integer.hxx>
#include <TopTools_DataMapOfShapeListOfShape.hxx>
#include <TopTools_MapOfShape.hxx>
#include <Standard_Transient.hxx>
#include <TopTools_ListOfShape.hxx>
#include <TopTools_SequenceOfShape.hxx>
#include <TColStd_IndexedMapOfInteger.hxx>
#include <TColStd_SequenceOfBoolean.hxx>
#include <TColStd_SequenceOfInteger.hxx>
#include <TColStd_Array1OfBoolean.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColStd_SequenceOfReal.hxx>

#include <Message_ProgressRange.hxx>

class BRepTools_ReShape;
class TopoDS_Edge;
class TopoDS_Face;
class Geom_Surface;
class TopLoc_Location;
class Geom2d_Curve;
class Geom_Curve;

class BRepBuilderAPI_Sewing;
DEFINE_STANDARD_HANDLE(BRepBuilderAPI_Sewing, Standard_Transient)

//! �ṩ���·�����
//!
//! - ʶ����ܵ������߽磨�Ա�������������Լ�飨��C0��C1�ȣ���
//!
//! - ����������״��ϳ�һ����״��
//! �����ҵ�������״���ڴ��ڶ����ߵ�����£�������з�ϲ�����
//!
//! ��Ҫ���з�ϲ������ɰ����²���ʹ�ô˺�����
//! - ����һ���ն���
//! - Ĭ�Ϲ���Ϊ1.E - 06
//! - ���������
//! - �����ϲ���
//! - �������������и�ѡ�Ĭ��ֵΪTrue��
//! - ���幫��
//! - ��Ӵ���ϵ���״ -> Add
//! - ���м��� -> Perform
//! - ��������״
//! - ������Ҫ��������ɱ�
//! - ������Ҫ�����������
//! - ��������⣬���������Ϣ
class BRepBuilderAPI_Sewing : public Standard_Transient {
public:

  //! ����һ�������������ԵĶ���
  //! ��ͨ�Թ���
  //! ���ѡ���Ϊfalse��������м�飩
  //! �˻���״����ѡ��
  //! ���ɱ��и�ѡ��
  //! �����δ���ѡ��
  Standard_EXPORT BRepBuilderAPI_Sewing(const Standard_Real tolerance = 1.0e-06, const Standard_Boolean option1 = Standard_True, const Standard_Boolean option2 = Standard_True, const Standard_Boolean option3 = Standard_True, const Standard_Boolean option4 = Standard_False);

  //! ��Ҫʱ��ʼ������
  Standard_EXPORT void Init(const Standard_Real tolerance = 1.0e-06, const Standard_Boolean option1 = Standard_True, const Standard_Boolean option2 = Standard_True, const Standard_Boolean option3 = Standard_True, const Standard_Boolean option4 = Standard_False);

  //! ������������״��
  Standard_EXPORT void Load(const TopoDS_Shape& shape);

  //! �������ϻ������״
  Standard_EXPORT void Add(const TopoDS_Shape& shape);

  //! ���м���
  //! theProgress - �㷨�Ľ���ָʾ��
  Standard_EXPORT void Perform(const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! ��ȡ��Ϻ����״
  //! ��δ�������κ���״���򷵻ؿ���״
  //! ����Ϊ�桢�ǡ�ʵ��������
  Standard_EXPORT const TopoDS_Shape& SewedShape() const;

  //! ����������
  Standard_EXPORT void SetContext(const Handle(BRepTools_ReShape)& theContext);

  //! ����������
  Standard_EXPORT const Handle(BRepTools_ReShape)& GetContext() const;

  //! ��ȡ���ɱߵ�������������һ���湲��ıߣ�
  Standard_EXPORT Standard_Integer NbFreeEdges() const;

  //! ��ȡÿ�����ɱ�
  Standard_EXPORT const TopoDS_Edge& FreeEdge(const Standard_Integer index) const;

  //! ��ȡ�����ߵ�����
  //! �����ɳ��������湲��ıߣ�
  Standard_EXPORT Standard_Integer NbMultipleEdges() const;

  //! ��ȡÿ��������
  Standard_EXPORT const TopoDS_Edge& MultipleEdge(const Standard_Integer index) const;

  //! ��ȡ�����ߵ����������������湲��ıߣ�
  Standard_EXPORT Standard_Integer NbContigousEdges() const;

  //! ��ȡÿ��������
  Standard_EXPORT const TopoDS_Edge& ContigousEdge(const Standard_Integer index) const;

  //! ��ȡ����ĳ�������ߵĲ��֣��ߣ�
  Standard_EXPORT const TopTools_ListOfShape& ContigousEdgeCouple(const Standard_Integer index) const;

  //! ָʾһ�������Ƿ��б߽磨��ʹ��SectionToBoundary֮ǰ��
  Standard_EXPORT Standard_Boolean IsSectionBound(const TopoDS_Edge& section) const;

  //! ��ȡ��ɸò��ֵ�ԭʼ�ߣ����ɱ߽磩��Ҫ��ס����Щ���ֹ����˹����ߡ�
  //! ����Ϣ���ڼ��ǳ���Ҫ����Ϊͨ��ԭʼ�ߣ����ǿ����ҵ��ò��������������档
  Standard_EXPORT const TopoDS_Edge& SectionToBoundary(const TopoDS_Edge& section) const;

  //! ��ȡ�˻���״������
  Standard_EXPORT Standard_Integer NbDegeneratedShapes() const;

  //! ��ȡÿ���˻���״
  Standard_EXPORT const TopoDS_Shape& DegeneratedShape(const Standard_Integer index) const;

  //! ָʾ�������״�Ƿ��˻�
  Standard_EXPORT Standard_Boolean IsDegenerated(const TopoDS_Shape& shape) const;

  //! ָʾ�������״�Ƿ��ѱ��޸�
  Standard_EXPORT Standard_Boolean IsModified(const TopoDS_Shape& shape) const;

  //! ��ȡ�޸ĺ����״
  Standard_EXPORT const TopoDS_Shape& Modified(const TopoDS_Shape& shape) const;

  //! ָʾ���������״�Ƿ��ѱ��޸�
  Standard_EXPORT Standard_Boolean IsModifiedSubShape(const TopoDS_Shape& shape) const;

  //! ��ȡ�޸ĺ������״
  Standard_EXPORT TopoDS_Shape ModifiedSubShape(const TopoDS_Shape& shape) const;

  //! ��ӡ��Ϣ
  Standard_EXPORT void Dump() const;

  //! ��ȡ��ɾ�������������С�ڹ�����棩
  Standard_EXPORT Standard_Integer NbDeletedFaces() const;

  //! ��ȡÿ����ɾ������
  Standard_EXPORT const TopoDS_Face& DeletedFace(const Standard_Integer index) const;

  //! ��ȡһ���޸ĺ����
  Standard_EXPORT TopoDS_Face WhichFace(const TopoDS_Edge& theEdg, const Standard_Integer index = 1) const;

  //! ��ȡ��ͬ����ģʽ��
  Standard_Boolean SameParameterMode() const;

  //! ������ͬ����ģʽ��
  void SetSameParameterMode(const Standard_Boolean SameParameterMode);

  //! ��ȡ���õĹ��
  Standard_Real Tolerance() const;

  //! ���ù���
  void SetTolerance(const Standard_Real theToler);

  //! ��ȡ���õ���С���
  Standard_Real MinTolerance() const;

  //! ������С����
  void SetMinTolerance(const Standard_Real theMinToler);

  //! ��ȡ���õ���󹫲�
  Standard_Real MaxTolerance() const;

  //! ������󹫲
  void SetMaxTolerance(const Standard_Real theMaxToler);

  //! ���ط�����ģʽ��Ĭ��ֵΪtrue��
  Standard_Boolean FaceMode() const;

  //! ���÷�����ģʽ��Ĭ��ֵΪtrue��
  void SetFaceMode(const Standard_Boolean theFaceMode);

  //! ���ط�ϸ����ߵ�ģʽ��Ĭ��ֵΪfalse��
  Standard_Boolean FloatingEdgesMode() const;

  //! ���÷�ϸ����ߵ�ģʽ��Ĭ��ֵΪfalse��
  //! �����и���ߵ�ģʽ��Ĭ��ֵΪfalse��
  //! �����и���ߵ�ģʽ��Ĭ��ֵΪfalse��
  void SetFloatingEdgesMode(const Standard_Boolean theFloatingEdgesMode);

  //! �����ںϲ������п��ǱߺͶ���ֲ������ģʽ
  Standard_Boolean LocalTolerancesMode() const;

  //! �����ںϲ������п��ǱߺͶ���ֲ������ģʽ
  //! �ڴ�����£��������� = �ҵĹ��� + ��1�Ĺ��� + ��2�Ĺ���;
  void SetLocalTolerancesMode(const Standard_Boolean theLocalTolerancesMode);

  //! ���÷����η��ģʽ��
  void SetNonManifoldMode(const Standard_Boolean theNonManifoldMode);

  //! ��ȡ�����η��ģʽ��
  //!
  //! �ڲ����� ---
  Standard_Boolean NonManifoldMode() const;

  DEFINE_STANDARD_RTTIEXT(BRepBuilderAPI_Sewing, Standard_Transient)

protected:

  //! ִ�в��ֵ��и����
  //! theProgress - �������ָʾ��
  Standard_EXPORT void Cutting(const Message_ProgressRange& theProgress = Message_ProgressRange());

  Standard_EXPORT void Merging(const Standard_Boolean passage, const Message_ProgressRange& theProgress = Message_ProgressRange());

  Standard_EXPORT Standard_Boolean IsMergedClosed(const TopoDS_Edge& Edge1, const TopoDS_Edge& Edge2, const TopoDS_Face& fase) const;

  Standard_EXPORT Standard_Boolean FindCandidates(TopTools_SequenceOfShape& seqSections, TColStd_IndexedMapOfInteger& mapReference, TColStd_SequenceOfInteger& seqCandidates, TColStd_SequenceOfBoolean& seqOrientations);

  Standard_EXPORT void AnalysisNearestEdges(const TopTools_SequenceOfShape& sequenceSec, TColStd_SequenceOfInteger& seqIndCandidate, TColStd_SequenceOfBoolean& seqOrientations, const Standard_Boolean evalDist = Standard_True);

  //! �ϲ�����ıߡ�
  Standard_EXPORT Standard_Boolean MergedNearestEdges(const TopoDS_Shape& edge, TopTools_SequenceOfShape& SeqMergedEdge, TColStd_SequenceOfBoolean& SeqMergedOri);

  Standard_EXPORT void EdgeProcessing(const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! ���¼���ϲ���ߵĹ�����
  Standard_EXPORT void EdgeRegularity(const Message_ProgressRange& theProgress = Message_ProgressRange());

  Standard_EXPORT void CreateOutputInformations();

  //! ����������U�������Ƿ��ա�
  Standard_EXPORT virtual Standard_Boolean IsUClosedSurface(const Handle(Geom_Surface)& surf, const TopoDS_Shape& theEdge, const TopLoc_Location& theloc) const;

  //! ����������V�������Ƿ��ա�
  Standard_EXPORT virtual Standard_Boolean IsVClosedSurface(const Handle(Geom_Surface)& surf, const TopoDS_Shape& theEdge, const TopLoc_Location& theloc) const;

  //! �˷�������Perform����
  //! theProgress - �������ָʾ��
  Standard_EXPORT virtual void FaceAnalysis(const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! �˷�������Perform����
  Standard_EXPORT virtual void FindFreeBoundaries();

  //! �˷�������Perform����
  //! theProgress - �������ָʾ��
  Standard_EXPORT virtual void VerticesAssembling(const Message_ProgressRange& theProgress = Message_ProgressRange());

  //! �˷�������Perform����
  Standard_EXPORT virtual void CreateSewedShape();

  //! �����ɱ߻�ȡ�߿�
  //! �˷�������EdgeProcessing����
  Standard_EXPORT virtual void GetFreeWires(TopTools_IndexedMapOfShape& MapFreeEdges,
    TopTools_SequenceOfShape& seqWires);

  //! �˷�������MergingOfSections����
  Standard_EXPORT virtual void EvaluateAngulars(TopTools_SequenceOfShape& sequenceSec, TColStd_Array1OfBoolean& secForward, TColStd_Array1OfReal& tabAng, const Standard_Integer indRef) const;

  //! �˷�������MergingOfSections����
  Standard_EXPORT virtual void EvaluateDistances(TopTools_SequenceOfShape& sequenceSec, TColStd_Array1OfBoolean& secForward, TColStd_Array1OfReal& tabAng, TColStd_Array1OfReal& arrLen, TColStd_Array1OfReal& tabMinDist, const Standard_Integer indRef) const;

  //! �˷�������SameParameterEdge����
  Standard_EXPORT virtual Handle(Geom2d_Curve) SameRange(const Handle(Geom2d_Curve)& CurvePtr, const Standard_Real FirstOnCurve, const Standard_Real LastOnCurve, const Standard_Real RequestedFirst, const Standard_Real RequestedLast) const;

  //! �˷�������SameParameterEdge����
  Standard_EXPORT virtual void SameParameter(const TopoDS_Edge& edge) const;

  //! �˷�������Merging����
  Standard_EXPORT virtual TopoDS_Edge SameParameterEdge(const TopoDS_Shape& edge, const TopTools_SequenceOfShape& seqEdges, const TColStd_SequenceOfBoolean& seqForward, TopTools_MapOfShape& mapMerged, const Handle(BRepTools_ReShape)& locReShape);

  //! �˷�������Merging����
  Standard_EXPORT virtual TopoDS_Edge SameParameterEdge(const TopoDS_Edge& edge1, const TopoDS_Edge& edge2, const TopTools_ListOfShape& listFaces1, const TopTools_ListOfShape& listFaces2, const Standard_Boolean secForward, Standard_Integer& whichSec, const Standard_Boolean firstCall = Standard_True);

  //! ����ͶӰ��������
  //! �˷�������Cutting����
  Standard_EXPORT void ProjectPointsOnCurve(const TColgp_Array1OfPnt& arrPnt, const Handle(Geom_Curve)& Crv, const Standard_Real first, const Standard_Real last, TColStd_Array1OfReal& arrDist, TColStd_Array1OfReal& arrPara, TColgp_Array1OfPnt& arrProj, const Standard_Boolean isConsiderEnds) const;

  //! ��ͶӰ�ϴ����и��
  //! �˷�������Cutting����
  Standard_EXPORT virtual void CreateCuttingNodes(const TopTools_IndexedMapOfShape& MapVert, const TopoDS_Shape& bound, const TopoDS_Shape& vfirst, const TopoDS_Shape& vlast, const TColStd_Array1OfReal& arrDist, const TColStd_Array1OfReal& arrPara, const TColgp_Array1OfPnt& arrPnt, TopTools_SequenceOfShape& seqNode, TColStd_SequenceOfReal& seqPara);

  //! ִ�б߽���и����
  //! �˷�������Cutting����
  Standard_EXPORT virtual void CreateSections(const TopoDS_Shape& bound, const TopTools_SequenceOfShape& seqNode, const TColStd_SequenceOfReal& seqPara, TopTools_ListOfShape& listEdge);

  //! ��SameParameterMode����Standard_True����ʹ��״�е����б߾�����ͬ�Ĳ���
  //! �˷�������Perform����
  Standard_EXPORT virtual void SameParameterShape();

  Standard_Real myTolerance; // ����
  Standard_Boolean mySewing; // ��ϱ�־
  Standard_Boolean myAnalysis; // ������־
  Standard_Boolean myCutting; // �и��־
  Standard_Boolean myNonmanifold; // �����α�־
  TopTools_IndexedDataMapOfShapeShape myOldShapes; // ����״����������ӳ��
  TopoDS_Shape mySewedShape; // ��Ϻ����״
  TopTools_IndexedMapOfShape myDegenerated; // �˻���״������ӳ��
  TopTools_IndexedMapOfShape myFreeEdges; // ���ɱߵ�����ӳ��
  TopTools_IndexedMapOfShape myMultipleEdges; // �����ߵ�����ӳ��
  TopTools_IndexedDataMapOfShapeListOfShape myContigousEdges; // �����ߵ���������ӳ��
  TopTools_DataMapOfShapeShape myContigSecBound; // ����������߽��ӳ��
  Standard_Integer myNbShapes; // ��״������
  Standard_Integer myNbVertices; // ���������
  Standard_Integer myNbEdges; // �ߵ�����
  TopTools_IndexedDataMapOfShapeListOfShape myBoundFaces; // �߽������������ӳ��
  TopTools_DataMapOfShapeListOfShape myBoundSections; // �߽粿�ֵ�ӳ��
  TopTools_DataMapOfShapeShape mySectionBound; // ������߽��ӳ��
  TopTools_IndexedDataMapOfShapeShape myVertexNode; // ������ڵ����������ӳ��
  TopTools_IndexedDataMapOfShapeShape myVertexNodeFree; // ���ɶ�����ڵ����������ӳ��
  TopTools_DataMapOfShapeListOfShape myNodeSections; // �ڵ��벿�ֵ�ӳ��
  TopTools_DataMapOfShapeListOfShape myCuttingNode; // �и�ڵ��ӳ��
  TopTools_IndexedMapOfShape myLittleFace; // С�������ӳ��
  TopoDS_Shape myShape; // ��״
  Handle(BRepTools_ReShape) myReShape; // ��״���ܾ��

private:

  Standard_Boolean myFaceMode; // ����ģʽ
  Standard_Boolean myFloatingEdgesMode; // �����߷��ģʽ
  Standard_Boolean mySameParameterMode; // ��ͬ����ģʽ
  Standard_Boolean myLocalToleranceMode; // �ֲ�����ģʽ
  Standard_Real myMinTolerance; // ��С����
  Standard_Real myMaxTolerance; // ��󹫲�
  TopTools_MapOfShape myMergedEdges; // �ϲ��ߵ�ӳ��
};

#include <BRepBuilderAPI_Sewing.lxx>

#endif // _BRepBuilderAPI_Sewing_HeaderFile