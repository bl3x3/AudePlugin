/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <QtWidgets/QDialog>
#include <string_view>

namespace AudeX {

	class DialogAbout : public QDialog {
		Q_OBJECT
	public:
		DialogAbout(QWidget* parent = nullptr);
		~DialogAbout();

		void addLibraryInfo(std::string_view libName, std::string_view libVersion);

	private:
		class Ui_DialogAbout* m_ui = nullptr;
	};

} // namespace AudeX
