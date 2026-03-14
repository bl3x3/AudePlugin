#pragma once
#include "AutoDesign.h"
class ADEAssemblySolver;
class ADEJointControl;
class ADEProduct;

class OCCAutoDesign : public AutoDesign {
public:
    OCCAutoDesign(const PROD_PTR& iospDstProd);

public:
    virtual int simulateFrameNumber() const override;
    virtual void updatePartSimulateFrame(int index) override;

    virtual bool FixBase(const PROD_PTR& iospDstProd) override;

    virtual bool MatchParts(const PROD_PTR& iospDstProd, const PART_PTR& ispPart1, const PART_PTR& ispPart2) override;

    virtual bool RunSolveConstraint() override;
    virtual std::map<std::string, saxMatrix> getPartMatrix() const override;

private:
    std::shared_ptr<ADEAssemblySolver> _solver;
    std::shared_ptr<ADEJointControl> _joint_control;
    std::shared_ptr<ADEProduct> _product;
    bool FixBase(PART_PTR& ispPart);
    bool SolveConstraint(const PART_PTR& iospPart1, const PART_PTR& iospPart2,
        const PRIM_IFP_PTR iospBasIFP1, const PRIM_IFP_PTR iospBasIFP2, SAX_CNT_PTR& ospCntData);
};
