#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class PlotAdjacentToDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class AdjacentDistrictData;
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    DataPtr clone(DataPtr data) const override;
};

class PlotAdjacentToDistrictRequirement::AdjacentDistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    AdjacentDistrictData();
    ~AdjacentDistrictData() override;
    GameCore::DistrictTypes m_district;  // 0x8
};

} // namespace GameCore::AI
