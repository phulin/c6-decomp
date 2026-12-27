#pragma once

#include "Libraries.hpp"
#include "MSVC2012.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include "GameEffects/RequirementSetDefinitionReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class GameRequirementSetAnalyzer {
public:
    struct RequirementInfo;
private:
    enum class TestType : int { ALL = 0, ANY = 1, NONE = 2, };
public:
    struct RequirementInfo {
        GameCore::AI::GameRequirementAnalysis * Requirement;
        GameCore::AI::GameRequirementAnalysis::DataPtr Data;
        bool InvertResult;
        // XP2 declaration 0x20eb0a0
        RequirementInfo();
    };
private:
    GameCore::AI::GameRequirementSetAnalyzer::TestType m_setType;
    ::Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, ::Types::LinearAlloc::Default<1, 0> > m_requirements;
public:
    GameRequirementSetAnalyzer();
    // XP2 declaration 0x20e4080
    GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > & analyzers);
    // XP2 declaration 0x20e43e0
    GameRequirementSetAnalyzer(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    // XP2 declaration 0x20e4430
    GameCore::AI::GameRequirementSetAnalyzer & operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    // XP2 declaration 0x20e44c0
    GameRequirementSetAnalyzer(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    // XP2 declaration 0x20e4510
    GameCore::AI::GameRequirementSetAnalyzer & operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    // XP2 declaration 0x20e4530
    ~GameRequirementSetAnalyzer();
    // XP2 declaration 0x20e4590
    bool MeetsRequirements(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
