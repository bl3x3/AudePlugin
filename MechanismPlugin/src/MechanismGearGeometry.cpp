#include "MechanismGearGeometry.h"

#include <BRepPrimAPI_MakeCylinder.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>

// Returns a plain cylinder at the addendum radius.
// Tooth markers are added separately by the caller (generateGearAtAngle)
// for robust rendering without complex boolean operations.
TopoDS_Shape generateInvoluteGear(int z, double m, double alpha,
                                  double faceWidth, double angleOffset)
{
    (void)z; (void)alpha; (void)angleOffset;

    double r = m * z / 2.0;
    double addendum = m;
    double outerR = r + addendum;

    return BRepPrimAPI_MakeCylinder(
        gp_Ax2(gp_Pnt(0.0, 0.0, -faceWidth / 2.0), gp_Dir(0.0, 0.0, 1.0)),
        outerR, faceWidth).Shape();
}
