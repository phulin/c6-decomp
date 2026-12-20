#include "GameCore/AI/AdjustExtraUnitEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4670
GameEffectAnalysis::AnalysisData* AdjustExtraUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<ExtraUnitData>();
    data->m_extraCopies = amount;
    data->m_unit = UnitTypes(type);
    return data.release();
}

// Linux XP2 RVA 0x20d47a0
bool AdjustExtraUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ExtraUnitData*>(baseData);
    if (!data) return false;
    if (!analysis.City && (!analysis.Unit || analysis.Unit->GetType() != int(data->m_unit))) return true;
    const auto* units = analysis.Player ? analysis.Player->GetUnits() : nullptr;
    if (!units || !units->unit_manager) return false;
    const auto& production = units->unit_manager->training.player;
    if (unsigned(data->m_unit) >= production.entries.size()) return false;
    const auto cost = production.GetCost(int(data->m_unit));
    Simulation::YieldAnalysis::Accumulate(analysis, int(unsigned(cost) * unsigned(data->m_extraCopies)));
    return true;
}

// Linux XP2 RVA 0x20dff60
AdjustExtraUnitEffect::ExtraUnitData::ExtraUnitData() = default;

// Linux XP2 RVA 0x20e2060
AdjustExtraUnitEffect::ExtraUnitData::~ExtraUnitData() = default;

} // namespace GameCore::AI
