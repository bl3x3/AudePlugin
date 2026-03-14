/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

namespace AudeX {

	class CommandImportDTModel : public Command {
	public:
		CommandImportDTModel(IAppContext* context);
		void execute() override;
		//bool getEnabledStatus() const override;

		static constexpr std::string_view Name = "import-dt-model";

	private:
		//void updateActionText(Document::Identifier docId);
	};

	class CommandDefineDTJoint : public Command {
	public:
		CommandDefineDTJoint(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "define-dt-joint";
	};

	class CommandDefineMovingGroup : public Command {
	public:
		CommandDefineMovingGroup(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "define-moving-group";
	};

	class CommandSignalMapping : public Command {
	public:
		CommandSignalMapping(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "signal-mapping";
	};

	class CommandExecuteDTSimulation : public Command {
	public:
		CommandExecuteDTSimulation(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "execute-dt-model";
	};

} // namespace AudeX
