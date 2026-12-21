#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1c40
const char * AdjustAttackerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1c50
void AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1c60
bool AdjustAttackerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StackPercent = args.GetNumericValue("StackPercent", 100).AsInt();
    return true;
}

} // namespace GameEffects::Effects
