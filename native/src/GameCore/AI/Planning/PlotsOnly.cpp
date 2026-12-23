#include "Types/VectorLifetime.inl"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x294a9d0
bool GameCore::AI::Planning::PlotsOnly::GetsCombatInfo() const {
    return false;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b78b0
PlotsOnly::PlotsOnly() = default;

// Linux XP2 RVA 0x21b78c0
PlotsOnly::~PlotsOnly() = default;

} // namespace GameCore::AI::Planning
