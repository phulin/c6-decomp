#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustDistrictAmenityEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5020
GameEffectAnalysis::AnalysisData* AdjustDistrictAmenityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<DistrictAmenityData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c5110
bool AdjustDistrictAmenityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictAmenityData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return false;
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, data->m_amount,
                                                  FixedPoint{analysis.DiscountRate},
                                                  analysis.StartTurn, analysis.TimeHorizon);
    if (value.raw == Simulation::AICities::invalid_value) return false;
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de480
AdjustDistrictAmenityEffect::DistrictAmenityData::DistrictAmenityData() = default;

// Linux XP2 RVA 0x20e1390
AdjustDistrictAmenityEffect::DistrictAmenityData::~DistrictAmenityData() = default;

} // namespace GameCore::AI
