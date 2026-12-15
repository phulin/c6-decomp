#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include <unordered_map>

namespace GameCore::AI {

class GameEffectAnalyzer {
public:
    GameEffectAnalyzer();
    ~GameEffectAnalyzer();
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    bool HasPendingRegistration(const GameEffects::SimpleModifierDefinition& mod) const;
    static bool SupportsDistrictModifier(const ModifierAnalyzer& analyzer);
    static bool SupportsBuildingModifier(const ModifierAnalyzer& analyzer);
    static bool SupportsImprovementModifier(const ModifierAnalyzer& analyzer);
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
private:
    static bool SupportsPlotYield(const ModifierAnalyzer& analyzer);
    static const GameRequirementSetAnalyzer* FindSubjectRequirements(unsigned hash);
    std::unordered_map<unsigned int, GameEffectAnalysis*> m_effectAnalyzers;  // 0x0
    std::unordered_map<unsigned int, GameCollectionAnalysis*> m_collectionAnalyzers;  // 0x48
    std::unordered_map<unsigned int, GameRequirementAnalysis*> m_requirementAnalyzers;  // 0x90
    std::unordered_map<unsigned int, GameRequirementSetAnalyzer> m_requirementSetAnalyzers;  // 0xd8
};

} // namespace GameCore::AI
