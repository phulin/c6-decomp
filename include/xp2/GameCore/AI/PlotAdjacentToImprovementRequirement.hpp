#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlotAdjacentToImprovementRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class AdjacentImprovementData;
    // XP2 declaration 0x20ede00
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edf40
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee060
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const;
};

class PlotAdjacentToImprovementRequirement::AdjacentImprovementData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f31d0
    AdjacentImprovementData();
    // XP2 declaration 0x20f3920
    virtual ~AdjacentImprovementData();
private:
    GameCore::ImprovementTypes m_improvement;  // 0x8
};

} // namespace xp2::GameCore::AI
