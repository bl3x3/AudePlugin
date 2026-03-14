/****************************************************************************
** Copyright (c) 2024, Fougue Ltd. <https://www.fougue.pro>
** All rights reserved.

****************************************************************************/

#pragma once

#include "../base/text_id.h"

#include <string_view>

namespace AudeX {

// Function called by the Application i18n system, see Application::addTranslator()
std::string_view qtAppTranslate(const TextId& text, int n);

} // namespace AudeX
