#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class GameRequirementAnalysis {
public:
    class AnalysisData;
    using DataPtr = const AnalysisData *;
    virtual DataPtr InitializeData(const GameEffects::Arguments&, const GameEffects::ArgumentList&) const = 0;
    virtual bool MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const = 0;
    virtual DataPtr clone(DataPtr data) const;
};

class GameRequirementAnalysis::AnalysisData {
public:
    AnalysisData();
    virtual ~AnalysisData();
};

} // namespace GameCore::AI
