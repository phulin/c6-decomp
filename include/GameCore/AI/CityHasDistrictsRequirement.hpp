#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CityHasDistrictsRequirement : public GameRequirementAnalysis {
public:
    struct NumDistrictsData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

struct CityHasDistrictsRequirement::NumDistrictsData : public GameRequirementAnalysis::AnalysisData {
    NumDistrictsData();
    ~NumDistrictsData() override;
    int m_numDistricts;  // 0x8
};

} // namespace GameCore::AI
