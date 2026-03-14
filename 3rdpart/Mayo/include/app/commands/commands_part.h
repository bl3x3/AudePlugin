/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/filepath.h"
#include "../base/span.h"
#include "commands_api.h"

namespace AudeX {

	class CommandBIntFeatPair : public Command {
	public:
		CommandBIntFeatPair(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "B-IFP";
	};

	class CommandCIntFeatPair : public Command {
        class CIFPairCaptureDlg *_dlg =nullptr;
	public:
		CommandCIntFeatPair(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "C-IFP";
	};

	class CommandIntFeatPairInfo : public Command {
	public:
		CommandIntFeatPairInfo(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "IFP-Info";
	};

	class CommandCreatePad : public Command {
	public:
		CommandCreatePad(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-pad";
	};

	class CommandCreateSub : public Command {
	public:
		CommandCreateSub(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-sub";
	};

	class CommandCreateRevolute : public Command {
	public:
		CommandCreateRevolute(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-revolute";
	};

	class CommandCreateCoordinateSystem : public Command {
	public:
		CommandCreateCoordinateSystem(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "create-coordinate-system";
	};

	class CommandDefineTolerence : public Command {
	public:
		CommandDefineTolerence(IAppContext* context);
		void execute() override;

		static constexpr std::string_view Name = "define-tolerence";
	};

} // namespace AudeX
