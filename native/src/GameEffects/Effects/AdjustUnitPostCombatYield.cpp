#include "GameEffects/Effects/AdjustUnitPostCombatYield.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23d85e0
void GameEffects::Effects::AdjustUnitPostCombatYield::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23d85f0
void GameEffects::Effects::AdjustUnitPostCombatYield::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23d8610
void GameEffects::Effects::AdjustUnitPostCombatYield::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23d8620
void GameEffects::Effects::AdjustUnitPostCombatYield::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2438650
bool GameEffects::Effects::AdjustUnitPostCombatYield::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d83e0
const char * AdjustUnitPostCombatYield::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD";
}

// Linux XP2 RVA 0x23d83f0
void AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
