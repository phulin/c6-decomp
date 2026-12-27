#pragma once

#include "Libraries.hpp"

struct lua_Debug;
struct lua_State;

using lua_Hook = void (*)(lua_State *, lua_Debug *);
