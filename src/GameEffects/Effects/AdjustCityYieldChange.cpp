#include "Types/Vector.inl"
#include "GameEffects/Effects/AdjustCityYieldChange.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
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
#include "au/GameEffects/Effects/AdjustCityYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2348db0
const char * AdjustCityYieldChange::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2348dc0
void AdjustCityYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2348dd0
bool AdjustCityYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> yieldIndices;
    const auto yieldEnd = args.GetDefinitionIndices(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), yieldIndices);

    m_Yields.clear();
    m_Yields.reserve(32);
    for (auto it = yieldIndices.begin(); it != yieldEnd; ++it)
        m_Yields.push_back(GameCore::YieldTypes(*it));

    std::array<FixedPointT<8>, 32> amounts;
    const auto amountEnd = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(32);
    for (auto it = amounts.begin(); it != amountEnd; ++it)
        m_Amounts.push_back(it->AsInt());

    return true;
}

// Linux XP2 RVA 0x2348f30
bool AdjustCityYieldChange::Apply(GameEffects::CityReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size())
            object->ChangeYieldChange(m_Yields[i], m_Amounts[i]);
    }
    return true;
}

// Linux XP2 RVA 0x2348fc0
bool AdjustCityYieldChange::Remove(GameEffects::CityReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size())
            object->ChangeYieldChange(m_Yields[i], static_cast<int>(0u - m_Amounts[i]));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>> autoregAdjustCityYieldChange;
}
