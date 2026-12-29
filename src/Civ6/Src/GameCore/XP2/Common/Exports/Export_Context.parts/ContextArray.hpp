#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Exports { class Context; }

namespace GameCore::Exports {

using ContextArray = eastl::vector<GameCore::Exports::Context *, eastl::allocator>;

} // namespace GameCore::Exports
