#pragma once

#include <QObject>
#include <QtPlugin>
#include "AudeXAppLib.h"

namespace AudeX {
class IAppContext;
class Application;
class GuiApplication;
class TaskManager;
class GuiDocument;
}
class AUDE_APP_LIB_API AudePluginInterface {
    AudeX::IAppContext* m_context = nullptr;

protected:
    AudeX::Application* app() const;
    AudeX::GuiApplication* guiApp() const;
    AudeX::TaskManager* taskMgr() const;
    AudeX::GuiDocument* currentGuiDocument() const;

public:

    virtual int execute() = 0;
    virtual QString name() = 0;
    virtual QString information() = 0;
    virtual QString icon() = 0;
    void setContext(AudeX::IAppContext* context);
};

#define AudePluginInterface_iid "com.Interface.AudePluginInterface"
Q_DECLARE_INTERFACE(AudePluginInterface, AudePluginInterface_iid)