#pragma once
#include <memory>
#include <unordered_map>
#include <stdint.h>
#include "MathData.h"

enum class ADEJointType;

class ADEPart;
class ADEProduct;
class ADEJointControl;
class ADEJoint;

namespace MbD {
class ASMTPart;
class ASMTAssembly;
class ASMTJoint;
class ASMTMarker;
class ASMTPart;
} // namespace MbD

class ADEAssemblySolver {
public:
    ADEAssemblySolver(const std::shared_ptr<ADEProduct>& product);
    ~ADEAssemblySolver() {}
    int solve(const std::shared_ptr<ADEJointControl>& joint_control);
    
    int simulateFrameNumber() const;
    void updatePartSimulateFrame(int index);

    std::map<std::string, saxMatrix> getPartMatrix() const;


private:
    struct MbDPartData {
        std::shared_ptr<MbD::ASMTPart> part;
        saxMatrix offsetPlc;
    };
    std::shared_ptr<ADEProduct> _product;
    std::shared_ptr<MbD::ASMTAssembly> mbdAssembly;
    std::unordered_map<uint64_t, MbDPartData> objectPartMap;

    bool bundleFixed; //是否拖拽

    std::shared_ptr<MbD::ASMTAssembly> makeMbdAssembly();

    void fixGroundedPart(const std::shared_ptr<const ADEPart>& part);

    std::shared_ptr<MbD::ASMTMarker> makeMbdMarker(const std::string& name, const saxMatrix& matrix);

    std::shared_ptr<MbD::ASMTPart> getMbDPart(const std::shared_ptr<const ADEPart>& part);

    MbDPartData getMbDData(const std::shared_ptr<const ADEPart>& part);

    std::shared_ptr<MbD::ASMTPart> makeMbdPart(const std::string& name, const saxMatrix& matrix, double mass);

    std::shared_ptr<MbD::ASMTJoint> makeMbdJoint(const std::shared_ptr<const ADEJoint>& joint);

    std::shared_ptr<MbD::ASMTJoint> makeMbdJointOfType(const std::shared_ptr<const ADEJoint>& joint, ADEJointType type);

    std::string handleOneSideOfJoint(const std::string& markerName, const std::shared_ptr<const ADEPart>& part, const saxMatrix& mark_matrix);

    std::shared_ptr<MbD::ASMTJoint> makeMbdJointDistance(const std::shared_ptr<const ADEJoint>& joint);

    void setNewPlacements();

    saxMatrix getMbdPlacement(std::shared_ptr<MbD::ASMTPart> mbdPart) const;
};