#pragma once

#include "xp2/types.hpp"

namespace GameCore::AI {

class GameRequirementAnalysis {
public:
    class AnalysisData;
    using DataPtr = const AnalysisData *;
};

class GameRequirementAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20f38b0
    AnalysisData();
    // XP2 declaration 0x20f38e0
    // XP2 declaration 0x20f39b0
    virtual ~AnalysisData();
};

} // namespace GameCore::AI
