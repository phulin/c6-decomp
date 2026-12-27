#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "au/GameCore/Trade/MovementPathFinder.cpp.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x26aeba0
MovementPathFinder::MovementPathFinder() : m_ePlayer(PlayerTypes::NO_PLAYER), m_uiModifiers(0) {}

// Linux XP2 RVA 0x26aec00
void MovementPathFinder::Initialize(const Pathfinder::InitializationParameters & kParams) {
    Pathfinder::Instance::Initialize(kParams);
}

// Linux XP2 RVA 0x26aec10
void MovementPathFinder::Uninitialize() {
    Pathfinder::Instance::Uninitialize();
}

// Linux XP2 RVA 0x26aebd0
// Linux XP2 RVA 0x26aebe0
MovementPathFinder::~MovementPathFinder() = default;

} // namespace GameCore::Trade
