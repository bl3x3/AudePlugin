/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "commands_api.h"

namespace AudeX {

	class CommandSaveViewImage : public Command {
	public:
		CommandSaveViewImage(IAppContext* context);
		void execute() override;
		bool getEnabledStatus() const override;

		static constexpr std::string_view Name = "save-view-image";
	};

	class CommandInspectXde : public Command {
	public:
		CommandInspectXde(IAppContext* context);
		void execute() override;
		bool getEnabledStatus() const override;

		static constexpr std::string_view Name = "inspect-xde";
	};

	class CommandEditOptions : public Command {
	public:
		CommandEditOptions(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "edit-options";
	};

} // namespace AudeX
