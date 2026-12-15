#include "GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0a90
GameEffectAnalysis::AnalysisData* AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new LuxuryDiversityData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c0b80
bool AdjustCityExtraAmenityForLuxuryDiversityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;
    const auto& resources = analysis.City->GetResources();
    if (!resources.parent || !resources.area) return false;
    const auto count = resources.CountLocalResources(Utilities::MakeHash("RESOURCECLASS_LUXURY"));
    const int amount = int(unsigned(count) * unsigned(static_cast<const LuxuryDiversityData*>(baseData)->m_amount));
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    if (value.raw == Simulation::AICities::invalid_value) return false;
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20ddc60
AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData::LuxuryDiversityData() = default;

// Linux XP2 RVA 0x20e0f30
AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData::~LuxuryDiversityData() = default;

} // namespace GameCore::AI
