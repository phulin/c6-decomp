#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class ModifierAnalyzer {
public:
    // XP2 declaration 0x2052df0
    ModifierAnalyzer(const GameCore::AI::ModifierAnalyzer &);
    // XP2 declaration 0x20e7c70
    ModifierAnalyzer();
    // XP2 declaration 0x20e7c90
    ~ModifierAnalyzer();
private:
    GameCore::AI::GameEffectAnalysis * EffectAnalyzer;  // 0x0
    GameCore::AI::GameCollectionAnalysis * CollectionAnalyzer;  // 0x8
    unsigned int SubjectRequirementHash;  // 0x10
    GameEffects::ModifierId ModifierId;  // 0x18
    xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * EffectAnalyzerData;  // 0x30
};

} // namespace xp2::GameCore::AI
