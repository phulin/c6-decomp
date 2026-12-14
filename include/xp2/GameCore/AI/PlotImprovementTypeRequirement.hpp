#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlotImprovementTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class ImprovementTypeData;
    // XP2 declaration 0x20f0da0
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0ee0
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f0f30
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const;
};

class PlotImprovementTypeRequirement::ImprovementTypeData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3580
    ImprovementTypeData();
    // XP2 declaration 0x20f3c30
    virtual ~ImprovementTypeData();
private:
    GameCore::ImprovementTypes m_improvement;  // 0x8
};

} // namespace xp2::GameCore::AI
