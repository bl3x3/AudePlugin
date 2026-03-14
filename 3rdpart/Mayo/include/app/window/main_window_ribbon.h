/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "SARibbonMainWindow.h"

#include "commands_api.h"
#include "../base/filepath.h"
#include "../base/messenger.h"
#include "../base/task_manager.h"
#include "../base/text_id.h"

#include <QtWidgets/QMainWindow>
#include <unordered_map>

class SARibbonPannel;
class SARibbonCategory;
class SARibbonActionsManager;
class SARibbonCustomizeWidget;
class SARibbonApplicationWidget;
class QComboBox;

#include "SARibbonPannelItem.h"

namespace AudeX {

	class GuiApplication;
	class GuiDocument;
	class IWidgetMainPage;
	class WidgetMainControl;
	class WidgetMainHome;

	// Provides the root widget of the application GUI
	// It creates and owns the various available commands(actions)
	class MainWindowRibbon : public SARibbonMainWindow {
		Q_OBJECT
		AUDEX_DECLARE_TEXT_ID_FUNCTIONS(AudeX::MainWindowRibbon)

	public:
		MainWindowRibbon(GuiApplication* guiApp, QWidget* parent = nullptr);
		~MainWindowRibbon();

		void openDocumentsFromList(Span<const FilePath> listFilePath);

	protected:
		void showEvent(QShowEvent* event) override;
		void closeEvent(QCloseEvent* event) override;

	private:
		void addPage(IAppContext::Page page, IWidgetMainPage* pageWidget);

		void createCommands();
		void createGeneralCommands();
		void createCurveCommands();
		void createSurfaceCommands();
		void createPartCommands();
		void createAssemblyCommands();
		void createDTSimulationCommands();

		template<typename CmdType, typename... Args> void addGenCommand(Args... p) {
			m_genCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		template<typename CmdType, typename... Args> void addCrvCommand(Args... p) {
			m_crvCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		template<typename CmdType, typename... Args> void addSrfCommand(Args... p) {
			m_srfCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		template<typename CmdType, typename... Args> void addPrtCommand(Args... p) {
			m_prtCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		template<typename CmdType, typename... Args> void addAsmCommand(Args... p) {
			m_asmCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		template<typename CmdType, typename... Args> void addSimCommand(Args... p) {
			m_simCmdContainer.addNamedCommand<CmdType>(std::forward<Args>(p)...);
		}

		// SARibbon
		void createRibbon();
		void createRibbonAppButton();

		void addPannelAction(SARibbonPannel* pPannel, const CommandContainer& iContainer, std::string_view commandName,
			SARibbonPannelItem::RowProportion iRowProp = SARibbonPannelItem::Large);

		void createPluginCategory(SARibbonCategory* pPage);
		void createViewCategory(SARibbonCategory* pPage);
		void createPartCategory(SARibbonCategory* pPage);
		void createAssemblyCategory(SARibbonCategory* pPage);
		void createDTVerifyCategory(SARibbonCategory* pPage);
		void createToolsCategory(SARibbonCategory* pPage);
		void createWindowCategory(SARibbonCategory* pPage);
		void createHelpCategory(SARibbonCategory* pPage);

		void onOperationFinished(bool ok, const QString& msg);
		void onGuiDocumentAdded(GuiDocument* guiDoc);
		void onGuiDocumentErased(GuiDocument* guiDoc);

		void onMessage(MessageType msgType, const QString& text);

		void updateControlsActivation();
		void updateCurrentPage();

		IWidgetMainPage* widgetMainPage(IAppContext::Page page) const;
		WidgetMainHome* widgetPageHome() const;
		WidgetMainControl* widgetPageDocuments() const;

		friend class AppContext;

	private:
		// 创建ActionsManager，实现actions的管理以及SARibbonBar的自定义
		void createActionsManager();
		QAction* createAction(const QString& text, const QString& iconurl, const QString& objName);
		QAction* createAction(const QString& text, const QString& iconurl);

	private Q_SLOTS:
		void onStyleClicked(int id);
		void onRibbonThemeCombChanged(int index);
		void onActionWordWrapTriggered(bool b);
		void onStackPageChanged();

	private:
		IAppContext* m_appContext = nullptr;
		GuiApplication* m_guiApp = nullptr;

		CommandContainer m_PluginCmdContainer;
		CommandContainer m_genCmdContainer;
		CommandContainer m_crvCmdContainer;
		CommandContainer m_srfCmdContainer;
		CommandContainer m_prtCmdContainer;
		CommandContainer m_asmCmdContainer;
		CommandContainer m_simCmdContainer;

		TaskManager m_taskMgr;
		std::unordered_map<IAppContext::Page, IWidgetMainPage*> m_mapWidgetPage;

		QAction* m_actionWordWrap = nullptr;

		QComboBox* m_combRibbonTheme = nullptr;

		SARibbonCustomizeWidget* m_customWidget = nullptr;
		SARibbonActionsManager* m_actionsManager = nullptr;
		SARibbonApplicationWidget* m_appBtnWidget = nullptr;

		class Ui_MainWindowRibbon* m_ui = nullptr;
	};

} // namespace AudeX
