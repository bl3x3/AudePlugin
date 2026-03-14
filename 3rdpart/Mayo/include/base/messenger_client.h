/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

namespace AudeX {

	class Messenger;

	// Provides a link to a Messenger object
	// The object returned by MessengerClient::messenger() is guaranteed to be non-nullptr
	class MessengerClient {
	public:
		MessengerClient();

		Messenger* messenger() const { return m_messenger; }
		void setMessenger(Messenger* messenger);

	private:
		Messenger* m_messenger = nullptr;
	};

} // namespace AudeX
