#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustNumberStolenTechsEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d91d0
GameEffectAnalysis::AnalysisData* AdjustNumberStolenTechsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &SpyBonusData::m_Amount);
}

// Linux XP2 RVA 0x20d92c0
bool AdjustNumberStolenTechsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const SpyBonusData*>(baseData);
    for (const auto& unit : analysis.Player->GetUnits()->GetList().Native()) {
        for (const auto& node : unit.GetOperationQueue()) {
            if (Types::GetHash(UnitOperationTypes(node.runtime_id)) != 0xd8687469u) continue;
            const auto spy = PseudoYieldTypes(Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_SPY"));
            const auto income = ValueManager::NormalizePseudoYields(FixedPoint{data.m_Amount}, spy,
                                                                     analysis.Player, PlayerTypes{-1});
            const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate},
                                                                  analysis.StartTurn);
            Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
        }
    }
    return true;
}

// Linux XP2 RVA 0x20e06f0
AdjustNumberStolenTechsEffect::SpyBonusData::SpyBonusData() = default;

// Linux XP2 RVA 0x20e28f0
AdjustNumberStolenTechsEffect::SpyBonusData::~SpyBonusData() = default;

} // namespace GameCore::AI
