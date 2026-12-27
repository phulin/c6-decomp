#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnPhase; }

namespace GameCore::Phase {

using TurnPhaseReferenceVec = eastl::vector<const GameCore::Definition::TurnPhase *, eastl::allocator>;

} // namespace GameCore::Phase
