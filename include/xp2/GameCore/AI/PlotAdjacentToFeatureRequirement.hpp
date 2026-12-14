#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlotAdjacentToFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class AdjacentFeatureData;
    // XP2 declaration 0x20edba0
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edce0
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eddb0
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const;
};

class PlotAdjacentToFeatureRequirement::AdjacentFeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3190
    AdjacentFeatureData();
    // XP2 declaration 0x20f3900
    virtual ~AdjacentFeatureData();
private:
    GameCore::FeatureTypes m_feature;  // 0x8
};

} // namespace xp2::GameCore::AI
