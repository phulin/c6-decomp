#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CityHasGoodDistrictRequirement : public GameRequirementAnalysis {
public:
    struct DistrictData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

struct CityHasGoodDistrictRequirement::DistrictData : public GameRequirementAnalysis::AnalysisData {
    DistrictData();
    ~DistrictData() override;
    GameCore::DistrictTypes m_district;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    int m_amount;  // 0x10
};

} // namespace GameCore::AI
