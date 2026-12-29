#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerInternationalTradeRouteYieldModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier>> autoregAdjustPlayerInternationalTradeRouteYieldModifier;
}
