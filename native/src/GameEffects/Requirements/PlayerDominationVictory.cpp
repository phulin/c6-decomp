#include "GameEffects/Requirements/PlayerDominationVictory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23ba690
void PlayerDominationVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bab40
// Linux XP2 RVA 0x23bac10
PlayerDominationVictory::~PlayerDominationVictory() {
    m_OnCityBuiltEventHandle.Unsubscribe();
    m_OnCityDestroyedEventHandle.Unsubscribe();
    m_OnCityRazedEventHandle.Unsubscribe();
    m_OnPlayerRemovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23ba680
const char* PlayerDominationVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_DOMINATION_VICTORY";
}

} // namespace GameEffects::Requirements
