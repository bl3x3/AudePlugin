#pragma once
#include <map>
#include <string>
#include <qstring.h>

#define MPlugin() AudePluginManager::getInstance()

class AudePluginInterface;
class AudePluginManager {
    AudePluginManager() {}
    AudePluginManager(const AudePluginManager &) = delete;
    AudePluginManager(const AudePluginManager &&) = delete;
    ~AudePluginManager() {}
    std::map<QString, AudePluginInterface *> m_plugins;

public:
    static AudePluginManager *getInstance() {
        static AudePluginManager instance;
        return &instance;
    }

    int init();
    AudePluginInterface *load(const QString &path);
    const std::map<QString, AudePluginInterface *> &plugins() const { return m_plugins; }
};