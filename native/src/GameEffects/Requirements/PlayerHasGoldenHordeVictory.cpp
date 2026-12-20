#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381f90
void PlayerHasGoldenHordeVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2382a60
void PlayerHasGoldenHordeVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2382680
// Linux XP2 RVA 0x23826e0
PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381f80
const char* PlayerHasGoldenHordeVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY";
}

} // namespace GameEffects::Requirements
