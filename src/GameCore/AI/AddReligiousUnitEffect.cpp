#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd9b0
GameEffectAnalysis::AnalysisData* AddReligiousUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<UnitData>();
    data->m_religiousUnit = UnitTypes(int(type));
    return data.release();
}

// Linux XP2 RVA 0x20bda80
bool AddReligiousUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto type = static_cast<const UnitData*>(baseData)->m_religiousUnit;
    if (type == UnitTypes{-1}) return true;
    FixedPoint best{0};
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [slot, city] : cities->GetList()) {
        const auto value = ValueManager::Value(type, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
                                               analysis.TimeHorizon, *analysis.Player, city) / FixedPoint{10};
        if (best < value) best = value;
    }
    Simulation::YieldAnalysis::Accumulate(analysis, best.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dd740
AddReligiousUnitEffect::UnitData::UnitData() = default;

// Linux XP2 RVA 0x20e0d10
AddReligiousUnitEffect::UnitData::~UnitData() = default;

} // namespace GameCore::AI
