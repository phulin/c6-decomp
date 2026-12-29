#pragma once

#include "Reconstruction/inc/Libraries.hpp"

enum HksError { HKS_NO_ERROR = 0, LUA_ERRSYNTAX = -4, LUA_ERRFILE = -5, LUA_ERRRUN = -100, LUA_ERRMEM = -200, LUA_ERRERR = -300, HKS_THROWING_ERROR = -500, HKS_GC_YIELD = 1, };
