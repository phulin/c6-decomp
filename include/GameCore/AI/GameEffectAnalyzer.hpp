#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include <unordered_map>

namespace GameCore::AI {

class GameEffectAnalyzer {
public:
    // XP2 declaration 0x20e4650
    GameEffectAnalyzer();
    // XP2 declaration 0x20e7c20
    ~GameEffectAnalyzer();
    // XP2 declaration 0x20e7d60
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    static bool SupportsOwnerAmenity(const ModifierAnalyzer& analyzer);
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
private:
    std::unordered_map<unsigned int, GameEffectAnalysis*> m_effectAnalyzers;  // 0x0
    std::unordered_map<unsigned int, GameCollectionAnalysis*> m_collectionAnalyzers;  // 0x48
    std::unordered_map<unsigned int, GameRequirementAnalysis*> m_requirementAnalyzers;  // 0x90
    std::unordered_map<unsigned int, GameRequirementSetAnalyzer> m_requirementSetAnalyzers;  // 0xd8
};

} // namespace GameCore::AI
