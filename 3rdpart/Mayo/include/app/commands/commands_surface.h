/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

namespace AudeX {

	class CommandCreatePlane : public Command {
	public:
		CommandCreatePlane(IAppContext* context);
		void execute() override;
		bool getEnabledStatus() const override;

		static constexpr std::string_view Name = "create-plane";

	private:
		void updateActionText(Document::Identifier docId);
	};

	class CommandCreateSurface : public Command {
	public:
		CommandCreateSurface(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-surface";
	};

	class CommandSurfaceOperators : public Command {
	public:
		CommandSurfaceOperators(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "surface-operators";
	};

} // namespace AudeX
