#include "Civ6/Src/GameCore/Core/Common/Formation_MovementPathFinder.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "au/GameCore/Formation/MovementPathFinder.cpp.h"

namespace GameCore::Formation {

// Linux XP2 RVA 0x294b910
MovementPathFinder::MovementPathFinder()
    : m_pkPathFormation(nullptr), m_uiModifiers(0), m_searchTurns(0),
      m_searchMovesRemaining(0), m_searchOffset(0) {}

// Linux XP2 RVA 0x294b970
void MovementPathFinder::Initialize(const GameCore::Pathfinder::InitializationParameters& kParams) {
    Pathfinder::TwoLayer::Initialize(kParams);
}

// Linux XP2 RVA 0x294b980
void MovementPathFinder::Uninitialize() {
    Pathfinder::TwoLayer::Uninitialize();
}

} // namespace GameCore::Formation
