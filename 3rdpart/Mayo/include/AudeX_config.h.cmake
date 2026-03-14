/****************************************************************************
** Copyright (c) 2025, HQXXKJ Ltd.
** All rights reserved.
****************************************************************************/

#pragma once

#cmakedefine AUDEX_WITH_TESTS
#cmakedefine AUDEX_HAVE_ASSIMP
#cmakedefine AUDEX_HAVE_ASSIMP_aiGetVersionPatch
#cmakedefine AUDEX_HAVE_GMIO

#ifdef HAVE_RAPIDJSON
#  define OPENCASCADE_HAVE_RAPIDJSON
#endif
