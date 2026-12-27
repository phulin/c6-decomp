#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustIdentityPerTurnFromNearbyGreatWorks.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustIdentityPerTurnFromNearbyGreatWorks.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d16f0
const char * AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_GREAT_WORKS"; }

// Linux XP2 RVA 0x23d1700
void AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1710
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    return true;
}

// Linux XP2 RVA 0x23d17f0
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Apply(GameEffects::PlayerReference object) {
    if (m_DomesticCities) object->EditCulturalIdentity().ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(m_Amount);
    if (m_ForeignCities) object->EditCulturalIdentity().ChangeForeignIdentityPerTurnFromNearbyGreatWorks(m_Amount);
    return false;
}

// Linux XP2 RVA 0x23d1870
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Remove(GameEffects::PlayerReference object) {
    if (m_DomesticCities) object->EditCulturalIdentity().ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(-m_Amount);
    if (m_ForeignCities) object->EditCulturalIdentity().ChangeForeignIdentityPerTurnFromNearbyGreatWorks(-m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustIdentityPerTurnFromNearbyGreatWorks.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>> autoregAdjustIdentityPerTurnFromNearbyGreatWorks;
}
