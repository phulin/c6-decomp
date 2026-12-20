#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantUnitEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6420
GameEffectAnalysis::AnalysisData* GrantUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 256)).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GrantUnitData>();
    data->m_amount = amount;
    data->m_unit = UnitTypes(type);
    return data.release();
}

// Linux XP2 RVA 0x20d6560
bool GrantUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantUnitData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const auto* units = analysis.Player ? analysis.Player->GetUnits() : nullptr;
    if (!units || !units->unit_manager) return false;
    const auto& production = units->unit_manager->training.player;
    if (unsigned(data->m_unit) >= production.entries.size()) return false;
    const auto cost = production.GetCost(int(data->m_unit));
    const auto value = ValueManager::Value(data->m_unit, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon, *analysis.Player, *analysis.City);
    Simulation::YieldAnalysis::Accumulate(analysis, int(unsigned(std::max(cost, value.AsInt())) * unsigned(data->m_amount)));
    return true;
}

// Linux XP2 RVA 0x20e0180
GrantUnitEffect::GrantUnitData::GrantUnitData() = default;

// Linux XP2 RVA 0x20e2220
GrantUnitEffect::GrantUnitData::~GrantUnitData() = default;

} // namespace GameCore::AI
