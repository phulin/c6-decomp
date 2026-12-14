#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameRequirementAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlotImprovedResourceClassRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    class ResourceClassData;
    // XP2 declaration 0x20f1430
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f1540
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f1620
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    virtual xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const;
};

class PlotImprovedResourceClassRequirement::ResourceClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f3610
    ResourceClassData();
    // XP2 declaration 0x20f3cc0
    // XP2 declaration 0x20f3cf0
    virtual ~ResourceClassData();
private:
    String::Basic m_resourceClass;  // 0x8
};

} // namespace xp2::GameCore::AI
