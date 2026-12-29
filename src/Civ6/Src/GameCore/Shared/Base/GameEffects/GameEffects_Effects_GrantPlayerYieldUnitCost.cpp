#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPlayerYieldUnitCost.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>> autoregGrantPlayerYieldUnitCost;
}
