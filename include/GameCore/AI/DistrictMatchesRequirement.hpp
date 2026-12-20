#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class DistrictMatchesRequirement : public GameRequirementAnalysis {
    struct DistrictTypeData;
public:
    DataPtr InitializeData(
        const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

struct DistrictMatchesRequirement::DistrictTypeData : public GameRequirementAnalysis::AnalysisData {
    DistrictTypeData();
    ~DistrictTypeData() override;
    GameCore::DistrictTypes m_district;  // 0x8
};

} // namespace GameCore::AI
