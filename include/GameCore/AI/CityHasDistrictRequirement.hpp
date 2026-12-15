#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CityHasDistrictRequirement : public GameRequirementAnalysis {
public:
    struct DistrictTypeData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

struct CityHasDistrictRequirement::DistrictTypeData : public GameRequirementAnalysis::AnalysisData {
    DistrictTypeData();
    ~DistrictTypeData() override;
    GameCore::DistrictTypes m_districtType;  // 0x8
};

} // namespace GameCore::AI
