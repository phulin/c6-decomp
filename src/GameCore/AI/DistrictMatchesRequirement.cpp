#include "GameCore/AI/DistrictMatchesRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef380
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("DistrictType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<DistrictTypeData>();
    // Linux XP2 RVA 0x20f2dc0
    const auto matches = [&found](const Definition::District* const& row) {
        return found->second == row->GetDistrictType();
    };
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        if (!matches(row.get())) continue;
        data->m_district = DistrictTypes(row->GetCollectionIndex());
        return data.release();
    }
    // Native leaves the slot unwritten on a miss. Keep it nonmatching.
    data->m_district = DistrictTypes{-1};
    return data.release();
}

// Linux XP2 RVA 0x20ef4d0
bool DistrictMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto district = analysis.DistrictInstance
        ? DistrictTypes(analysis.DistrictInstance->work.GetType()) : analysis.District;
    return district != DistrictTypes{-1} && district == static_cast<const DistrictTypeData*>(data)->m_district;
}

// Linux XP2 RVA 0x20ef500
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<DistrictTypeData>();
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f3350
DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData() = default;

// Linux XP2 RVA 0x20f3a60
DistrictMatchesRequirement::DistrictTypeData::~DistrictTypeData() = default;

} // namespace GameCore::AI
