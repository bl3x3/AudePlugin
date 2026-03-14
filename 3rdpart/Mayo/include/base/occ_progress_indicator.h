/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#include "tkernel_utils.h"
#include <Message_ProgressIndicator.hxx>

namespace AudeX {

	class TaskProgress;

	// Provides implementation of OpenCascade-based progress indicator around AudeX::TaskProgress
	class OccProgressIndicator : public Message_ProgressIndicator {
	public:
		OccProgressIndicator(TaskProgress* progress);

		bool UserBreak() override;

#if OCC_VERSION_HEX >= OCC_VERSION_CHECK(7, 5, 0)
		void Show(const Message_ProgressScope& theScope, const bool isForce) override;
#else
		bool Show(const bool force) override;
#endif

	private:
		TaskProgress* m_progress = nullptr;
		const char* m_lastStepName = nullptr;
		int m_lastProgress = -1;
	};

} // namespace AudeX
