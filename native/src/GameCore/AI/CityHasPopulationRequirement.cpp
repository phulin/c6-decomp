#include "GameCore/AI/CityHasPopulationRequirement.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eee50
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::InitializeData(const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto data = std::make_unique<PopulationData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20eef80
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::clone(DataPtr data) const {
    if (!data) return nullptr;
    auto copy = std::make_unique<PopulationData>();
    copy->m_amount = static_cast<const PopulationData*>(data)->m_amount;
    return copy.release();
}

// Linux XP2 RVA 0x20eef50
bool CityHasPopulationRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    return baseData && analysis.City &&
           analysis.City->GetPopulation() >= static_cast<const PopulationData*>(baseData)->m_amount;
}

} // namespace GameCore::AI
