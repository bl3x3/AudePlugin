/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include <cstdint>

namespace AudeX {

	// Task identifier type
	using TaskId = uint64_t;

	// Reserved value for null tasks
	constexpr TaskId TaskId_null = UINT64_MAX;

	// Syntactic sugar for task auto-deletion flag(see TaskManager::run/exec())
	enum class TaskAutoDestroy { On, Off };

} // namespace AudeX
