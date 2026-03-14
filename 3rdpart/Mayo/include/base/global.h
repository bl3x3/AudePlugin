/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.

****************************************************************************/

#pragma once

#if defined(WIN64) || defined(_WIN64) || defined(__WIN64__) || defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)
#  define AUDEX_OS_WINDOWS
#elif defined(__APPLE__)
#  define AUDEX_OS_MAC
#elif defined(__linux__) || defined(__linux)
#  define AUDEX_OS_LINUX
#elif defined(__ANDROID__) || defined(ANDROID)
#  define AUDEX_OS_ANDROID
#  define AUDEX_OS_LINUX
#elif defined(__WEBOS__)
#  define AUDEX_OS_WEBOS
#  define AUDEX_OS_LINUX
#elif defined(__EMSCRIPTEN__)
#  define AUDEX_OS_WASM
#endif

#if !defined(AUDEX_OS_WINDOWS)
#  define AUDEX_OS_UNIX
#endif

// Avoid "unused parameter" warnings
#define AUDEX_UNUSED(x) (void)x;

namespace AudeX {

enum class CheckState { Off, Partially, On };

} // namespace AudeX
