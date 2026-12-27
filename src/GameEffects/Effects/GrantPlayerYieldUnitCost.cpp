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
#include "au/GameEffects/Effects/GrantPlayerYieldUnitCost.cpp.h"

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
    if (object) {
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(object->GetOwner());
        const auto kUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<uint32_t>(object->GetType()));
        if (kUnitInfo) {
            const int iPurchaseCost = GameCore::Rules::Economic::Get()
                .CalculatePurchaseCostFromProductionCost(kUnitInfo->GetCost(), GameCore::YIELD_GOLD);
            const FixedPointT<8u> xCost(
                GameCore::Rules::Economic::Get().AdjustForGameSpeed(iPurchaseCost));
            if (xCost > FixedPointT<8u>(0)) {
                const int iPercentOfCost = m_UnitCostPercent;
                const FixedPointT<8u> xAmount = xCost * FixedPointT<8u>(iPercentOfCost)
                    / FixedPointT<8u>(100);
                if (xAmount > FixedPointT<8u>(0)) {
                    kPlayer.GrantYield(m_Yield, FixedPointT<8u>(xAmount.AsInt()));
                    return true;
                }
            }
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>> autoregGrantPlayerYieldUnitCost;
}
