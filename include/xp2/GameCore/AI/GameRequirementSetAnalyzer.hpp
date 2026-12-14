#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class GameRequirementSetAnalyzer {
public:
    class RequirementInfo;
    // XP2 declaration 0x20e4080
    // DWARF: GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > & analyzers);
    GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, xp2::Type<"std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > >"> & analyzers);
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
private:
    xp2::Type<"GameCore::AI::GameRequirementSetAnalyzer::TestType"> m_setType;  // 0x0
    xp2::Type<"Types::Vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo, Types::LinearAlloc::Default<1, 0> >"> m_requirements;  // 0x8
};

class GameRequirementSetAnalyzer::RequirementInfo {
public:
    // XP2 declaration 0x20eb0a0
    RequirementInfo();
private:
    GameCore::AI::GameRequirementAnalysis * Requirement;  // 0x0
    xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> Data;  // 0x8
    bool InvertResult;  // 0x10
};

} // namespace xp2::GameCore::AI
