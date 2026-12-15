#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CityHasBuildingRequirement : public GameRequirementAnalysis {
public:
    struct BuildingTypeData;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    DataPtr clone(DataPtr data) const override;
};

struct CityHasBuildingRequirement::BuildingTypeData : public GameRequirementAnalysis::AnalysisData {
    BuildingTypeData();
    ~BuildingTypeData() override;
    GameCore::BuildingTypes m_buildingType;  // 0x8
};

} // namespace GameCore::AI
