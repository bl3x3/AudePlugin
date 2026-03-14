/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "commands_api.h"

namespace AudeX {

	class CommandReportBug : public Command {
	public:
		CommandReportBug(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "report-bug";
	};

	class CommandSystemInformation : public Command {
	public:
		CommandSystemInformation(IAppContext* context);
		void execute() override;

		static QString data();
		static constexpr std::string_view Name = "system-info";
	};

	class CommandAbout : public Command {
	public:
		CommandAbout(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "about";
	};

} // namespace AudeX
