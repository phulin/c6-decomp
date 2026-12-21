#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustIdentityPerTurnFromNearbyWonders.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Effects
