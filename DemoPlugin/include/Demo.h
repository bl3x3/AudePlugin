#pragma once
#include <QString>
#include "AudePluginInterface.h"
#include <QObject>
#include <QtPlugin>
#include <QtCore/qglobal.h>

#ifdef DemoPlugin_EXPORTS
#define DemoPlugin_API_EXPORT Q_DECL_EXPORT
#else
#define DemoPlugin_API_EXPORT Q_DECL_IMPORT
#endif

class DemoPlugin_API_EXPORT Demo :public QObject, public AudePluginInterface {
public:

  virtual int execute()override;
  virtual QString name()override;
  virtual QString information()override;
  virtual QString icon()override;
  Q_OBJECT
    Q_INTERFACES(AudePluginInterface)
    Q_PLUGIN_METADATA(IID AudePluginInterface_iid)
};