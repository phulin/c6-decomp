#pragma once

#include "Libraries.hpp"

struct lua_State;

using HksLogFunc = void (*)(lua_State *, const char *, ...);
