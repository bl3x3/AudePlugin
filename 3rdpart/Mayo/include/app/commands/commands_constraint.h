#pragma once
#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

class ADEContraintHandle;
namespace AudeX {

class ContraintCommand : public Command {
protected:
    std::shared_ptr<ADEContraintHandle> _handle;

public:
    ContraintCommand(IAppContext* context);
    virtual void execute() override {}
};

class CommandFixedJoint : public ContraintCommand {
public:
    CommandFixedJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "fixed joint";
};

class CommandRevoluteJoint : public ContraintCommand {
public:
    CommandRevoluteJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "revolute joint";
};

class CommandCylindricalContraint : public ContraintCommand {
public:
    CommandCylindricalContraint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "cylindrical contraint";
};

class CommandSliderJoint : public ContraintCommand {
public:
    CommandSliderJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "slider joint";
};

class CommandBallJoint : public ContraintCommand {
public:
    CommandBallJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "ball joint";
};

class CommandDistanceJoint : public ContraintCommand {
public:
    CommandDistanceJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "distance joint";
};

class CommandParallelJoint : public ContraintCommand {
public:
    CommandParallelJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "parallel joint";
};

class CommandPerpendicularJoint : public ContraintCommand {
public:
    CommandPerpendicularJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "perpendicular joint";
};

class CommandAngleJoint : public ContraintCommand {
public:
    CommandAngleJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "angle joint";
};

class CommandRackPinionJoint : public ContraintCommand {
public:
    CommandRackPinionJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "rack pinion joint";
};

class CommandScrewJoint : public ContraintCommand {
public:
    CommandScrewJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "screw joint";
};

class CommandGearsJoint : public ContraintCommand {
public:
    CommandGearsJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "gears joint";
};

class CommandBeltJoint : public ContraintCommand {
public:
    CommandBeltJoint(IAppContext* context);
    void execute() override;
    static constexpr std::string_view Name = "belt joint";
};

}