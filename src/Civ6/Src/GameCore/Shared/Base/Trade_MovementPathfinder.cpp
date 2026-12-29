#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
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

} // namespace GameCore::Trade
