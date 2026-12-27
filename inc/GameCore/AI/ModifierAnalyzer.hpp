#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class GameCollectionAnalysis; }

#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/Identifier.hpp"
#include "GameEffects/ModifierId.hpp"
#include "uint.hpp"

namespace GameCore::AI {

struct ModifierAnalyzer {
    GameCore::AI::GameEffectAnalysis * EffectAnalyzer;
    GameCore::AI::GameCollectionAnalysis * CollectionAnalyzer;
    uint SubjectRequirementHash;
    GameEffects::ModifierId ModifierId;
    GameCore::AI::GameEffectAnalysis::AnalysisData * EffectAnalyzerData;
    // XP2 declaration 0x20e7c70
    ModifierAnalyzer();
    // XP2 declaration 0x20e7c90
    ~ModifierAnalyzer();
};

} // namespace GameCore::AI
