#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldModifier.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ecb0
const char * AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234ecc0
void AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ecd0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);

    std::array<unsigned int, 32> yields;
    const auto yield_end = args.GetDefinitionIndices("YieldType", GameCore::Definitions::GetYieldDefinitions(), yields);
    m_Yields.clear();
    m_Yields.reserve(yields.size());
    for (auto it = yields.begin(); it != yield_end; ++it)
        m_Yields.push_back(GameCore::YieldTypes(*it));

    std::array<FixedPointT<8>, 32> amounts;
    const auto amount_end = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != amount_end; ++it)
        m_Amounts.push_back(*it);
    return true;
}

// Linux XP2 RVA 0x234ee10
bool AdjustPlayerInternationalTradeRouteYieldModifier::Apply(GameEffects::PlayerReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size()) {
            object->EditTrade().ChangeInternationalYieldModifier(
                m_Yields[i], GameCore::FixedPoint(m_Amounts[i]) / GameCore::FixedPoint(100));
        }
    }
    return true;
}

// Linux XP2 RVA 0x234eef0
bool AdjustPlayerInternationalTradeRouteYieldModifier::Remove(GameEffects::PlayerReference object) {
    for (std::size_t i = 0; i < m_Yields.size(); ++i) {
        if (i < m_Amounts.size())
            object->EditTrade().ChangeInternationalYieldModifier(m_Yields[i], -m_Amounts[i] / GameCore::FixedPoint(100));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>> autoregAdjustPlayerInternationalTradeRouteYieldModifier;
}
