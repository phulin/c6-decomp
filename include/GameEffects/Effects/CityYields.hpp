#pragma once

#include "GameEffects/Effects/CityEffect.hpp"
#include "Types/Vector.hpp"

#include <algorithm>
#include <span>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431640 0x2431670
struct AdjustCityYieldChange : CityEffect {
    AdjustCityYieldChange();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

    Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0>> m_Yields;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_Amounts;
};

// Linux XP2 RVA 0x24316b0 0x24316e0
struct AdjustCityYieldModifier : CityEffect {
    AdjustCityYieldModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

    Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0>> m_Yields;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_Amounts;
};

} // namespace GameEffects::Effects

namespace Simulation::YieldEffects {

// Hotseat and governor rules already have collection indices and signed Q8 amounts.
template<class Effect>
void SetResolvedArguments(Effect& effect, std::span<const int> types, std::span<const int> amounts) {
    effect.m_Yields.clear();
    effect.m_Yields.reserve(32);
    for (int type : types.first(std::min<std::size_t>(types.size(), 32)))
        effect.m_Yields.push_back(GameCore::YieldTypes(type));
    effect.m_Amounts.clear();
    effect.m_Amounts.reserve(32);
    for (int value : amounts.first(std::min<std::size_t>(amounts.size(), 32)))
        effect.m_Amounts.push_back(GameCore::FixedPoint::AsInt(value));
}

} // namespace Simulation::YieldEffects
