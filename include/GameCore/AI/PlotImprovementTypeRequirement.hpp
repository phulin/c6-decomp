#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class PlotImprovementTypeRequirement : public GameCore::AI::GameRequirementAnalysis {
public:
    struct ImprovementTypeData;
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    // DWARF: virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
    // DWARF: virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
    DataPtr clone(DataPtr data) const override;
};

struct PlotImprovementTypeRequirement::ImprovementTypeData : public GameRequirementAnalysis::AnalysisData {
    ImprovementTypeData();
    ~ImprovementTypeData() override;
    GameCore::ImprovementTypes m_improvement;  // 0x8
};

} // namespace GameCore::AI
