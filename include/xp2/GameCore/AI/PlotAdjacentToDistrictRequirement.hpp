#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlotAdjacentToDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class AdjacentDistrictData;
    // XP2 declaration 0x20ed790
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20ed8e0
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ed9d0
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const;
};

class PlotAdjacentToDistrictRequirement::AdjacentDistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3170
    AdjacentDistrictData();
    // XP2 declaration 0x20f38c0
    virtual ~AdjacentDistrictData();
private:
    GameCore::DistrictTypes m_district;  // 0x8
};

} // namespace xp2::GameCore::AI
