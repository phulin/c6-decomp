#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustIdentityPerTurnFromNearbyWonders.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustIdentityPerTurnFromNearbyWonders.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d18f0
const char * AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_WONDERS"; }

// Linux XP2 RVA 0x23d1900
void AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1910
bool AdjustIdentityPerTurnFromNearbyWonders::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    return true;
}

// Linux XP2 RVA 0x23d19f0
bool AdjustIdentityPerTurnFromNearbyWonders::Apply(GameEffects::PlayerReference object) {
    if (m_DomesticCities) {
        object->EditCulturalIdentity().ChangeDomesticIdentityPerTurnFromNearbyWonders(m_Amount);
    }
    if (m_ForeignCities) {
        object->EditCulturalIdentity().ChangeForeignIdentityPerTurnFromNearbyWonders(m_Amount);
    }
    return false;
}

// Linux XP2 RVA 0x23d1a70
bool AdjustIdentityPerTurnFromNearbyWonders::Remove(GameEffects::PlayerReference object) {
    if (m_DomesticCities) {
        object->EditCulturalIdentity().ChangeDomesticIdentityPerTurnFromNearbyWonders(-m_Amount);
    }
    if (m_ForeignCities) {
        object->EditCulturalIdentity().ChangeForeignIdentityPerTurnFromNearbyWonders(-m_Amount);
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustIdentityPerTurnFromNearbyWonders.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>> autoregAdjustIdentityPerTurnFromNearbyWonders;
}
