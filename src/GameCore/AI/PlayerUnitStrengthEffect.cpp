#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca9d0
GameEffectAnalysis::AnalysisData* PlayerUnitStrengthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new UnitCombatStrengthData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20caac0
bool PlayerUnitStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Unit || analysis.Unit1 == UnitTypes{-1} || analysis.Count <= 0) return true;
    const auto* enemy = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (enemy->GetCombat() <= 0) return true;
    const auto amount = static_cast<const UnitCombatStrengthData*>(baseData)->m_amount;
    const float scaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
    const float strength = float(analysis.Unit->health.GetCombat(false)) + float(amount) * scaling;
    const float advantage = std::max(0.0f, strength - float(enemy->GetCombat()));
    const int bonus = std::min(10, int(advantage * float(analysis.Count)));
    analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue, bonus);
    return true;
}

// Linux XP2 RVA 0x20debe0
PlayerUnitStrengthEffect::UnitCombatStrengthData::UnitCombatStrengthData() = default;

// Linux XP2 RVA 0x20e17b0
PlayerUnitStrengthEffect::UnitCombatStrengthData::~UnitCombatStrengthData() = default;

} // namespace GameCore::AI
