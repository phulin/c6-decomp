#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameCore::AI { class GameCollectionAnalysis; }
namespace GameCore::AI { class GameEffectAnalysis; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { class GameRequirementAnalysis; }
namespace GameCore::AI { class GameRequirementSetAnalyzer; }
namespace GameCore::AI { struct ModifierAnalyzer; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"

namespace GameCore::AI {

class GameEffectAnalyzer {
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameEffectAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameEffectAnalysis *> > > m_effectAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameCollectionAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameCollectionAnalysis *> > > m_collectionAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > m_requirementAnalyzers;
    std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementSetAnalyzer, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementSetAnalyzer> > > m_requirementSetAnalyzers;
public:
    // XP2 declaration 0x20e4650
    GameEffectAnalyzer();
    // XP2 declaration 0x20e7c20
    ~GameEffectAnalyzer();
    // XP2 declaration 0x20e7d60
    bool InitializeModifierAnalysis(const GameEffects::ModifierDefinitionReference & mod, GameCore::AI::ModifierAnalyzer & analyzer);
    // XP2 declaration 0x20e7f70
    static bool AnalyzeModifier(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::ModifierAnalyzer & analyzer, GameCore::AI::AiMapChanges & changes);
};

} // namespace GameCore::AI
