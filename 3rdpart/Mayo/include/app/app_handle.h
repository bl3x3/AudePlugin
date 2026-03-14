/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/text_id.h"
#include "recent_files.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QVersionNumber>

#include <fmt/format.h>

#include <vector>

namespace AudeX {

	class AppModule;
	class GuiDocument;
	class GuiApplication;

	// Provides an i18n context for the current file(main.cpp)
	class Main {
		AUDEX_DECLARE_TEXT_ID_FUNCTIONS(AudeX::Main)
		Q_DECLARE_TR_FUNCTIONS(AudeX::Main)
	};

	namespace {

		// Stores arguments(options) passed at command line
		struct CommandLineArguments {
			QString themeName;
			FilePath filepathSettings;
			FilePath filepathLog;
			bool includeDebugLogs = true;
			std::vector<FilePath> listFilepathToOpen;
			bool showSystemInformation = false;
		};

	} // namespace

	// Parses command line and process Qt builtin options(basically --version and --help)
	extern CommandLineArguments processCommandLine();

	// Set OpenCascade environment variables defined in a settings file(INI format)
	static void initOpenCascadeEnvironment(const FilePath& settingsFilepath);

	// Helper to query the OpenGL version string
	[[maybe_unused]] static std::string queryGlVersionString();

	// Helper to parse a string containing a semantic version eg "4.6.5 CodeNamed"
	// Note: only major and minor versions are detected
	[[maybe_unused]] static QVersionNumber parseSemanticVersionString(std::string_view strVersion);

	Thumbnail createGuiDocumentThumbnail(GuiDocument* guiDoc, QSize size);

	// Initializes "GUI" objects
	extern void initGui(GuiApplication* guiApp);

	extern void registIOSystem(AppModule* appModule, GuiApplication* guiApp);

	// Initializes and runs AudeX application
	extern int runApp(QCoreApplication* qtApp);

	// Defined in tests/runtests.cpp
	int runTests(int argc, char* argv[]);

} // namespace AudeX
