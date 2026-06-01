#pragma once

#include <TopoDS_Shape.hxx>
#include "MechanismDialog.h"  // for CamMotionLaw enum

// Normalized motion function: s(φ) for φ ∈ [0, 1], s(0)=0, s(1)=1
using NormalizedMotionFunc = double (*)(double phi);

// Get the motion function for a given law
NormalizedMotionFunc getMotionLawFunc(CamMotionLaw law);

// Generate a cam profile as a 3D solid from a user-selected motion law.
//   Rb       - base circle radius
//   h        - total lift
//   camWidth - axial width of the cam
//   betaRise, betaDwell, betaFall - phase angles in radians
//   law      - motion law
TopoDS_Shape generateCamProfile(double Rb, double h, double camWidth,
    double betaRise, double betaDwell, double betaFall,
    CamMotionLaw law);
