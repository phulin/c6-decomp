#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustIdentityPerTurnFromNearbyWonders.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>> autoregAdjustIdentityPerTurnFromNearbyWonders;
}
