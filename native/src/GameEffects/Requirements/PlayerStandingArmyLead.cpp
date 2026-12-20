#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2388e10
void PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389290
void PlayerStandingArmyLead::OnUnitChanged() { Invalidate(); }

// Linux XP2 RVA 0x23890e0
// Linux XP2 RVA 0x2389190
PlayerStandingArmyLead::~PlayerStandingArmyLead() {
    m_OnUnitCreatedHandle.Unsubscribe();
    m_OnUnitPromotionEarnedHandle.Unsubscribe();
    m_OnUnitDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388e00
const char* PlayerStandingArmyLead::GetTypeName() {
    return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD";
}

} // namespace GameEffects::Requirements
