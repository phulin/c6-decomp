#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Lua {

using TempUnitArray = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Instance *, 8, 1, 51> >;

} // namespace GameCore::Lua
