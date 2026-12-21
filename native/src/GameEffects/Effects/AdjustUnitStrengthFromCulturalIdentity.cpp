#include "FixedPointT.inl"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a98f0
const char * AdjustUnitStrengthFromCulturalIdentity::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_FROM_CITY_CULTURAL_IDENTITY"; }

// Linux XP2 RVA 0x23a9900
void AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9910
bool AdjustUnitStrengthFromCulturalIdentity::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iMaxAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_iThresholdPercent = args.GetNumericValue("ThresholdPercent", 100).AsInt();
    m_iCalculatedAmount = 0;
    return true;
}

} // namespace GameEffects::Effects
