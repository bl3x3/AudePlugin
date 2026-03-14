/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/settings.h"

#include <QtCore/QSettings>

namespace AudeX {

// Provides QSettings backend for application settings storage
class QSettingsStorage : public Settings::Storage {
public:
    QSettingsStorage() = default;
    QSettingsStorage(const QString& fileName, QSettings::Format format);

    bool contains(std::string_view key) const override;
    Settings::Variant value(std::string_view key) const override;
    void setValue(std::string_view key, const Settings::Variant& value) override;
    void sync() override;

    const QSettings& get() const { return m_storage; }

private:
    QSettings m_storage;
};

} // namespace AudeX
