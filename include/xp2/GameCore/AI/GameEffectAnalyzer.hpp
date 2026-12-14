#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class GameEffectAnalyzer {
public:
    // XP2 declaration 0x20e4650
    GameEffectAnalyzer();
    // XP2 declaration 0x20e7c20
    ~GameEffectAnalyzer();
    // XP2 declaration 0x20e7d60
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    // XP2 declaration 0x20e7f70
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
private:
    xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameEffectAnalysis *> > >"> m_effectAnalyzers;  // 0x0
    xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameCollectionAnalysis *> > >"> m_collectionAnalyzers;  // 0x48
    xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > >"> m_requirementAnalyzers;  // 0x90
    xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementSetAnalyzer> > >"> m_requirementSetAnalyzers;  // 0xd8
};

} // namespace xp2::GameCore::AI
