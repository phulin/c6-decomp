#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include <unordered_map>
#include <utility>
#include <vector>

namespace GameCore::AI {

class GameRequirementSetAnalyzer {
public:
    class RequirementInfo;
    // DWARF: GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::MSVC2012::unordered_map<unsigned int, GameCore::AI::GameRequirementAnalysis *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::AI::GameRequirementAnalysis *> > > & analyzers);
    GameRequirementSetAnalyzer(GameEffects::RequirementSetDefinitionReference & definition, std::unordered_map<unsigned int, GameRequirementAnalysis*> & analyzers);
    GameRequirementSetAnalyzer(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    GameCore::AI::GameRequirementSetAnalyzer & operator=(const GameCore::AI::GameRequirementSetAnalyzer & rhs);
    GameRequirementSetAnalyzer(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    GameCore::AI::GameRequirementSetAnalyzer & operator=(GameCore::AI::GameRequirementSetAnalyzer && rhs);
    ~GameRequirementSetAnalyzer();
    bool MeetsRequirements(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::AiMapChanges & changes) const;
private:
    enum class TestType : int { ALL, ANY, NONE };
    TestType m_setType{TestType::ALL};  // 0x0
    std::vector<GameCore::AI::GameRequirementSetAnalyzer::RequirementInfo> m_requirements;  // 0x8
};

class GameRequirementSetAnalyzer::RequirementInfo {
public:
    RequirementInfo();
    RequirementInfo(RequirementInfo&& other) noexcept
        : Requirement(other.Requirement), Data(std::exchange(other.Data, nullptr)), InvertResult(other.InvertResult) {}
    ~RequirementInfo() { delete Data; }
    friend class GameRequirementSetAnalyzer;
private:
    GameCore::AI::GameRequirementAnalysis * Requirement;  // 0x0
    GameRequirementAnalysis::DataPtr Data;  // 0x8
    bool InvertResult;  // 0x10
};

} // namespace GameCore::AI
