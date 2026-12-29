#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIdentityPerTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityIdentityPerTurn.cpp.h"

// Linux XP2 RVA 0x23a3240
bool GameEffects::Effects::AdjustCityIdentityPerTurn::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3120
const char * AdjustCityIdentityPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN"; }

// Linux XP2 RVA 0x23a3130
void AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3140
bool AdjustCityIdentityPerTurn::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a31c0
bool AdjustCityIdentityPerTurn::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3200
bool AdjustCityIdentityPerTurn::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>> autoregAdjustCityIdentityPerTurn;
}
