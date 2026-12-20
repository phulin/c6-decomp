#include "GameCore/AI/AdjustAlliancePlayerStrengthEffect.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbdb0
GameEffectAnalysis::AnalysisData* AdjustAlliancePlayerStrengthEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &AllianceStrengthData::m_Amount);
}

// Linux XP2 RVA 0x20dbea0
bool AdjustAlliancePlayerStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Unit || analysis.Unit1 == UnitTypes{-1} || analysis.Count <= 0) return true;
    const auto* enemy = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (enemy->GetCombat() <= 0) return true;
    const auto advantage = [&] {
        const float combat = float(analysis.Unit->health.GetCombat(false));
        const float scale = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
        const auto amount = static_cast<const AllianceStrengthData*>(baseData)->m_Amount;
        return combat + float(amount) * scale - float(enemy->GetCombat());
    };
    const float count = float(analysis.Count);
    if (!(advantage() < 0.0f))
        Simulation::YieldAnalysis::Accumulate(analysis, int(advantage() * count));
    return true;
}

// Linux XP2 RVA 0x20e0b40
AdjustAlliancePlayerStrengthEffect::AllianceStrengthData::AllianceStrengthData() = default;

// Linux XP2 RVA 0x20e2b10
AdjustAlliancePlayerStrengthEffect::AllianceStrengthData::~AllianceStrengthData() = default;

} // namespace GameCore::AI
