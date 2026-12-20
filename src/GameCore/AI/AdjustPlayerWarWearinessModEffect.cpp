#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AdjustPlayerWarWearinessModEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db8c0
GameEffectAnalysis::AnalysisData* AdjustPlayerWarWearinessModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool enemy = processor.GetBooleanValue("Enemy", false);
    const bool domestic = processor.GetBooleanValue("Domestic", false);
    const bool overall = processor.GetBooleanValue("Overall", false);
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!(enemy || domestic || overall) || !amount) return nullptr;
    auto data = std::make_unique<WarWearinessData>();
    data->m_Amount = amount;
    data->m_Halved = !overall && (enemy != domestic);
    return data.release();
}

// Linux XP2 RVA 0x20dba60
bool AdjustPlayerWarWearinessModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const WarWearinessData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return true;
    for (const auto& [id, city] : cities->GetList()) {
        const auto& sources = city.growth.amenities;
        const int weariness = sources.diplomacy ? sources.diplomacy->GetCityWarWeariness(city.GetID())
                                                : sources.war_weariness;
        float amount = (1.0f + float(data->m_Amount) * -0.01f) * float(weariness);
        if (data->m_Halved) amount *= 0.5f;
        const auto value = ValueManager::AmenityValue(*analysis.Player, city, int(amount),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20e0b00
AdjustPlayerWarWearinessModEffect::WarWearinessData::WarWearinessData() = default;

// Linux XP2 RVA 0x20e2ad0
AdjustPlayerWarWearinessModEffect::WarWearinessData::~WarWearinessData() = default;

} // namespace GameCore::AI
