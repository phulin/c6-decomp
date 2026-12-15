#include "GameCore/AI/AdjustCityEntertainmentEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c06b0
GameEffectAnalysis::AnalysisData* AdjustCityEntertainmentEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new EntertainmentData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c07a0
bool AdjustCityEntertainmentEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;
    const int amount = static_cast<const EntertainmentData*>(baseData)->m_amount;
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    if (value.raw == Simulation::AICities::invalid_value) return false;
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20ddc20
AdjustCityEntertainmentEffect::EntertainmentData::EntertainmentData() = default;

// Linux XP2 RVA 0x20e0ef0
AdjustCityEntertainmentEffect::EntertainmentData::~EntertainmentData() = default;

} // namespace GameCore::AI
