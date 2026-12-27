#pragma once

#include "Libraries.hpp"

namespace Lua {

enum Type { TYPE_NONE = -1, TYPE_NIL = 0, TYPE_NUMBER = 3, TYPE_BOOLEAN = 1, TYPE_STRING = 4, TYPE_TABLE = 5, TYPE_FUNCTION = 6, TYPE_USERDATA = 7, TYPE_LIGHTUSERDATA = 2, TYPE_THREAD = 8, };

} // namespace Lua
