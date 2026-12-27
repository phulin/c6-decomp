#include "GameCore/Formation/MovementPathFinder.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameCore/Formation/MovementPathFinder.cpp.h"

namespace GameCore::Formation {

// Linux XP2 RVA 0x294b910
MovementPathFinder::MovementPathFinder()
    : m_pkPathFormation(nullptr), m_uiModifiers(0), m_searchTurns(0),
      m_searchMovesRemaining(0), m_searchOffset(0) {}

// Linux XP2 RVA 0x294b940
// Linux XP2 RVA 0x294b950
MovementPathFinder::~MovementPathFinder() = default;

// Linux XP2 RVA 0x294b970
void MovementPathFinder::Initialize(const GameCore::Pathfinder::InitializationParameters& kParams) {
    Pathfinder::TwoLayer::Initialize(kParams);
}

// Linux XP2 RVA 0x294b980
void MovementPathFinder::Uninitialize() {
    Pathfinder::TwoLayer::Uninitialize();
}

} // namespace GameCore::Formation
