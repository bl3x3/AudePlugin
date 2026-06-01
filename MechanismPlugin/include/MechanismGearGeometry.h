#pragma once

#include <TopoDS_Shape.hxx>

// Generate a true involute spur gear as a 3D solid.
//   z          - number of teeth
//   m          - module (mm)
//   alpha      - pressure angle (radians)
//   faceWidth  - gear face width (mm)
//   angleOffset- rotation offset (radians) for animation
TopoDS_Shape generateInvoluteGear(int z, double m, double alpha,
                                  double faceWidth, double angleOffset = 0.0);
