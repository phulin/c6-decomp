#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldModifierFromFaith.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityYieldModifierFromFaith.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349470
const char * AdjustCityYieldModifierFromFaith::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_FROM_FAITH"; }

// Linux XP2 RVA 0x2349480
void AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349490
bool AdjustCityYieldModifierFromFaith::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349550
bool AdjustCityYieldModifierFromFaith::Apply(GameEffects::CityReference object) {
    object->ChangeYieldModifierFromFaithCity(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349570
bool AdjustCityYieldModifierFromFaith::Remove(GameEffects::CityReference object) {
    object->ChangeYieldModifierFromFaithCity(m_YieldType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldModifierFromFaith.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>> autoregAdjustCityYieldModifierFromFaith;
}
