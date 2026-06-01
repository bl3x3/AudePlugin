#include "MechanismCamProfile.h"

#include <BRepPrimAPI_MakeCylinder.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Normalized motion law functions: s(phi), phi in [0,1], s(0)=0, s(1)=1

static double harmonicMotion(double phi) {
    return (1.0 - cos(M_PI * phi)) / 2.0;
}

static double cycloidalMotion(double phi) {
    return phi - sin(2.0 * M_PI * phi) / (2.0 * M_PI);
}

static double modifiedSineMotion(double phi) {
    const double K = 1.0 / (4.0 + M_PI);
    const double beta1 = 0.125;

    if (phi <= beta1) {
        return K * (M_PI * phi / beta1 - 0.25 * sin(4.0 * M_PI * phi / beta1));
    } else if (phi <= 1.0 - beta1) {
        double t = phi - beta1;
        double beta2 = 1.0 - 2.0 * beta1;
        return K * (2.0 + M_PI * t / beta2
                    - 2.25 * sin(M_PI / 3.0 + 4.0 * M_PI * t / (3.0 * beta2)));
    } else {
        double t = phi - (1.0 - beta1);
        return K * (4.0 + M_PI * t / beta1
                    - 0.25 * sin(4.0 * M_PI * t / beta1));
    }
}

static double poly345Motion(double phi) {
    double p2 = phi * phi;
    double p3 = p2 * phi;
    return 10.0 * p3 - 15.0 * p2 * p2 + 6.0 * p3 * p2;
}

NormalizedMotionFunc getMotionLawFunc(CamMotionLaw law) {
    switch (law) {
    case CamMotionLaw::Harmonic:     return harmonicMotion;
    case CamMotionLaw::Cycloidal:    return cycloidalMotion;
    case CamMotionLaw::ModifiedSine: return modifiedSineMotion;
    case CamMotionLaw::Poly345:      return poly345Motion;
    }
    return harmonicMotion;
}

TopoDS_Shape generateCamProfile(double Rb, double h, double camWidth,
    double betaRise, double betaDwell, double betaFall,
    CamMotionLaw law)
{
    (void)betaRise; (void)betaDwell; (void)betaFall; (void)law;

    // Eccentric circular cam: a cylinder whose center is offset from the rotation axis.
    //   e = h/2  (eccentricity — half the total lift)
    //   R = Rb + h/2  (disc radius — base radius plus eccentricity)
    // Total lift: (R + e) - (R - e) = 2e = h
    double e = h / 2.0;
    double discR = Rb + e;

    return BRepPrimAPI_MakeCylinder(
        gp_Ax2(gp_Pnt(e, 0.0, -camWidth / 2.0), gp_Dir(0.0, 0.0, 1.0)),
        discR, camWidth).Shape();
}
