#pragma once

#ifdef AUDEX_APP_EXPORTS
#define AUDE_APP_LIB_API __declspec(dllexport)
#else
#define AUDE_APP_LIB_API __declspec(dllimport)
#endif