#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "hksInt32.hpp"

using lua_CFunction = hksInt32 (*)(lua_State *);
