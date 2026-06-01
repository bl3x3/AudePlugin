#pragma once
#include <QString>
#include "AudePluginInterface.h"
#include <QObject>
#include <QtPlugin>
#include <QtCore/qglobal.h>

#ifdef MechanismPlugin_EXPORTS
#define MechanismPlugin_API_EXPORT Q_DECL_EXPORT
#else
#define MechanismPlugin_API_EXPORT Q_DECL_IMPORT
#endif

class MechanismPlugin_API_EXPORT Mechanism : public QObject, public AudePluginInterface {
public:
	virtual int execute() override;
	virtual QString name() override;
	virtual QString information() override;
	virtual QString icon() override;
	Q_OBJECT
	Q_INTERFACES(AudePluginInterface)
	Q_PLUGIN_METADATA(IID AudePluginInterface_iid)
};
