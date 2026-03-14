/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

namespace AudeX {

	class CommandCreatePoint : public Command {
	public:
		CommandCreatePoint(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-point";
	};

	class CommandCreateLine : public Command {
	public:
		CommandCreateLine(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-line";
	};

	class CommandCreateCurve : public Command {
	public:
		CommandCreateCurve(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-curve";

	private:
		
	};

	class CommandCreateSpline : public Command {
	public:
		CommandCreateSpline(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-spline";
	};

} // namespace AudeX
