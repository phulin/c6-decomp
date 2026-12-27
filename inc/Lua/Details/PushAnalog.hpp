#pragma once

#include "Libraries.hpp"

namespace Lua::Details {

template<class T>
struct PushAnalog {
    using Result = T;
};

} // namespace Lua::Details
