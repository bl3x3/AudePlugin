#ifndef _BRepAlgoAPI_Fuse_HeaderFile
#define _BRepAlgoAPI_Fuse_HeaderFile

#include <Standard.hxx>
#include <Standard_DefineAlloc.hxx>

#include <BRepAlgoAPI_BooleanOperation.hxx>
class BOPAlgo_PaveFiller;
class TopoDS_Shape;

//! The class provides Boolean fusion operation
//! between arguments and tools  (Boolean Union).
class BRepAlgoAPI_Fuse : public BRepAlgoAPI_BooleanOperation {
public:

  DEFINE_STANDARD_ALLOC

    //! Empty constructor
    Standard_EXPORT BRepAlgoAPI_Fuse();
  Standard_EXPORT virtual ~BRepAlgoAPI_Fuse();

  //! Empty constructor
  //! <PF> - PaveFiller object that is carried out
  Standard_EXPORT BRepAlgoAPI_Fuse(const BOPAlgo_PaveFiller& PF);

  //! Constructor with two shapes
  //! <S1>  -argument
  //! <S2>  -tool
  //! <anOperation> - the type of the operation
  //! Obsolete
  Standard_EXPORT BRepAlgoAPI_Fuse(const TopoDS_Shape& S1, const TopoDS_Shape& S2,
    const Message_ProgressRange& theRange = Message_ProgressRange());

  //! Constructor with two shapes
  //! <S1>  -argument
  //! <S2>  -tool
  //! <anOperation> - the type of the operation
  //! <PF> - PaveFiller object that is carried out
  //! Obsolete
  Standard_EXPORT BRepAlgoAPI_Fuse(const TopoDS_Shape& S1, const TopoDS_Shape& S2, const BOPAlgo_PaveFiller& aDSF,
    const Message_ProgressRange& theRange = Message_ProgressRange());

protected:

private:
};

#endif // _BRepAlgoAPI_Fuse_HeaderFile