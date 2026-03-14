/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "grid_helper.h"
#include "list_helper.h"
#include <QtCore/QFileInfo>

namespace AudeX {

	class WidgetHomeFiles : public QWidget {
		Q_OBJECT
	public:
		WidgetHomeFiles(QWidget* parent = nullptr);

	signals:
		void newDocumentRequested();
		void openDocumentsRequested();
		void recentFileOpenRequested(const QFileInfo& fp);

	protected:
		void resizeEvent(QResizeEvent* event) override;
		void showEvent(QShowEvent* event) override;

	private:
		GridHelper::View* m_gridView;
		GridHelper::ProxyModel m_gridModel;
		ListHelper::ItemDelegate* m_gridDelegate;
	};

} // namespace AudeX
