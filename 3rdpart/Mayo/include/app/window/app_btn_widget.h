#ifndef APPLICATIONWIDGET_H
#define APPLICATIONWIDGET_H

#include <QWidget>

#include "SARibbonApplicationWidget.h"

class SARibbonMainWindow;

namespace AudeX {

	namespace Ui
	{
		class AppButtonWidget;
	}

	class AppButtonWidget : public SARibbonApplicationWidget
	{
		Q_OBJECT

	public:
		explicit AppButtonWidget(SARibbonMainWindow* parent = nullptr);
		~AppButtonWidget();

	private:
		Ui::AppButtonWidget* ui;
	};

}

#endif  // APPLICATIONWIDGET_H
