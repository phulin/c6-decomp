#include "GameCore/AI/PlotImprovementTypeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0da0
GameRequirementAnalysis::DataPtr PlotImprovementTypeRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ImprovementType");
    if (found == arguments.end()) return nullptr;
    // Linux XP2 RVA 0x20f3000
    const auto matches = [&found](const Definition::Improvement* const& row) {
        return found->second == row->GetImprovementType();
    };
    for (const auto& row : Definitions::GetImprovementDefinitions()) {
        if (!matches(row.get())) continue;
        auto data = std::make_unique<ImprovementTypeData>();
        data->m_improvement = ImprovementTypes(row->GetCollectionIndex());
        return data.release();
    }
    return nullptr;
}

// Linux XP2 RVA 0x20f0ee0
bool PlotImprovementTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ImprovementTypeData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetImprovementType() != ImprovementTypes{-1} &&
           analysis.Plot->GetImprovementType() == data->m_improvement;
}

// Linux XP2 RVA 0x20f0f30
GameRequirementAnalysis::DataPtr PlotImprovementTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ImprovementTypeData>();
    copy->m_improvement = static_cast<const ImprovementTypeData*>(data)->m_improvement;
    return copy.release();
}

// Linux XP2 RVA 0x20f3580
PlotImprovementTypeRequirement::ImprovementTypeData::ImprovementTypeData() = default;

// Linux XP2 RVA 0x20f3c30
PlotImprovementTypeRequirement::ImprovementTypeData::~ImprovementTypeData() = default;

} // namespace GameCore::AI
