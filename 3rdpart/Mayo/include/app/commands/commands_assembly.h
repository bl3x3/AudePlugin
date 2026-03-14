/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

namespace AudeX {

class CommandLoadProducts : public Command {
public:
    CommandLoadProducts(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "load-prods";
};

class CommandExplodeProduct : public Command {
public:
    CommandExplodeProduct(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "explode-prods";
};

class CommandAssembleProduct : public Command {
public:
    CommandAssembleProduct(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "assemble-prods";
};

class CommandAdjacentRelation : public Command {
public:
    CommandAdjacentRelation(IAppContext* context);
    void execute() override;
    bool getEnabledStatus() const override;

    static constexpr std::string_view Name = "adjacent-rel";
};

class CommandConnectRelation : public Command {
public:
    CommandConnectRelation(IAppContext* context);
    void execute() override;
    bool getEnabledStatus() const override;

    static constexpr std::string_view Name = "connect-rel";
};

class CommandSupportRelation : public Command {
public:
    CommandSupportRelation(IAppContext* context);
    void execute() override;
    bool getEnabledStatus() const override;

    static constexpr std::string_view Name = "support-rel";

private:
    void updateActionText(Document::Identifier docId);
};

class CommandInterferenceRelation : public Command {
public:
    CommandInterferenceRelation(IAppContext* context);
    void execute() override;
    bool getEnabledStatus() const override;

    static constexpr std::string_view Name = "intereference-rel";
};

class CommandSubassemblyIdentify : public Command {
public:
    CommandSubassemblyIdentify(IAppContext* context);
    void execute() override;
    bool getEnabledStatus() const override;

    static constexpr std::string_view Name = "subassembly-identify";

private:
    void updateActionText(Document::Identifier docId);
};

class CommandAssemblySequencePlanning : public Command {
public:
    CommandAssemblySequencePlanning(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "assembly-sequence";
};

class CommandAssemblyPathPlanning : public Command {
public:
    CommandAssemblyPathPlanning(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "assembly-path";
};

class CommandMechanismJoint : public Command {
    std::shared_ptr<std::thread> msp_th;

public:
    CommandMechanismJoint(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "mechanism-joint";
};

class CommandMechanismBuild : public Command {
public:
    CommandMechanismBuild(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "mechanism-build";
};

class CommandAssemblyTolerence : public Command {
public:
    CommandAssemblyTolerence(IAppContext* context);
    void execute() override;

    static constexpr std::string_view Name = "assembly-tolerence";
};

} // namespace AudeX
