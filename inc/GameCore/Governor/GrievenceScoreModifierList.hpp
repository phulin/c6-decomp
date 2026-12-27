#pragma once

#include "Libraries.hpp"

namespace GameCore::Governor { struct GrievenceScoreModifier; }

namespace GameCore::Governor {

using GrievenceScoreModifierList = eastl::vector<GameCore::Governor::GrievenceScoreModifier, eastl::allocator>;

} // namespace GameCore::Governor
