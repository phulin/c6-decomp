#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityIdentityPerTurn.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityIdentityPerTurn.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>> autoregAdjustCityIdentityPerTurn;
}
