#include "GameEffects/Effects/AdjustPlayerStrengthModifier.hpp"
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

// Linux XP2 RVA 0x23505b0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505c0
void GameEffects::Effects::AdjustPlayerStrengthModifier::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505d0
void GameEffects::Effects::AdjustPlayerStrengthModifier::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23505e0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2432390
bool GameEffects::Effects::AdjustPlayerStrengthModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350280
const char * AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
