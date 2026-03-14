/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <QtWidgets/QWidget>

namespace AudeX {

class GuiDocument;

// Widget panel dedicated to exploding of assemblies within a GuiDocument object
class WidgetExplodeAssembly : public QWidget {
    Q_OBJECT
public:
    WidgetExplodeAssembly(GuiDocument* guiDoc, QWidget* parent = nullptr);
    ~WidgetExplodeAssembly();

private:
    class Ui_WidgetExplodeAssembly* m_ui= nullptr;
    GuiDocument* m_guiDoc = nullptr;
};

} // namespace AudeX
