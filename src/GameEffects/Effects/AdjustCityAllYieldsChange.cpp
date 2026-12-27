#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityAllYieldsChange.hpp"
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
#include "au/GameEffects/Effects/AdjustCityAllYieldsChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a25a0
const char * AdjustCityAllYieldsChange::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_YIELDS_CHANGE"; }

// Linux XP2 RVA 0x23a25b0
void AdjustCityAllYieldsChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a25c0
bool AdjustCityAllYieldsChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2640
bool AdjustCityAllYieldsChange::Apply(GameEffects::CityReference object) {
    const auto & yields = GameCore::Definitions::GetYieldDefinitions();
    auto yield = yields.begin();
    const auto end = yields.end();
    for (; yield != end; ++yield) {
        const auto index = (*yield)->GetCollectionIndex();
        if (index != UINT32_MAX) {
            object->ChangeYieldChange(GameCore::YieldTypes(index), m_Amount);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a26c0
bool AdjustCityAllYieldsChange::Remove(GameEffects::CityReference object) {
    const auto & yields = GameCore::Definitions::GetYieldDefinitions();
    auto yield = yields.begin();
    const auto end = yields.end();
    for (; yield != end; ++yield) {
        const auto index = (*yield)->GetCollectionIndex();
        if (index != UINT32_MAX) {
            object->ChangeYieldChange(GameCore::YieldTypes(index), static_cast<int>(0u - m_Amount));
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAllYieldsChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>> autoregAdjustCityAllYieldsChange;
}
