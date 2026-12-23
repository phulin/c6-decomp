#include "GameCore/Definition/Yield.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c2f0
const char * GrantPlayerYieldUnitCost::GetTypeName() { return "EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST"; }

// Linux XP2 RVA 0x236c300
void GrantPlayerYieldUnitCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236c530
bool GrantPlayerYieldUnitCost::Remove(GameEffects::UnitReference object) { return true; }

// Linux XP2 RVA 0x236c310
bool GrantPlayerYieldUnitCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_UnitCostPercent = args.GetNumericValue("UnitCostPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236c3d0
bool GrantPlayerYieldUnitCost::Apply(GameEffects::UnitReference object) {
    if (!object) return false;

    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::UnitTypes unitType = object->GetType();
    const auto unit = units.At(static_cast<uint32_t>(unitType));
    if (!unit) return false;

    const int purchaseCost = GameCore::Rules::Economic::Get()
        .CalculatePurchaseCostFromProductionCost(unit->GetCost(), GameCore::YIELD_GOLD);
    const int adjustedCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(purchaseCost);
    const FixedPointT<8u> cost(adjustedCost);
    if (!(cost > FixedPointT<8u>(0))) return false;

    const FixedPointT<8u> amount = cost * FixedPointT<8u>(m_UnitCostPercent)
        / FixedPointT<8u>(100);
    if (!(amount > FixedPointT<8u>(0))) return false;

    player.GrantYield(m_Yield, FixedPointT<8u>(amount.AsInt()));
    return true;
}

} // namespace GameEffects::Effects
