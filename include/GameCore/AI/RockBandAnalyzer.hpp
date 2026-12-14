#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class RockBandAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    RockBandAnalyzer();
    // XP2 declaration 0x202b6c0
    // DWARF: void Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner);
    void Initialize(std::vector<GameCore::AI::RockBandAnalysis> & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x20362a0
    void ResetTurn();
    ~RockBandAnalyzer() override;
private:
    std::vector<GameCore::AI::RockBandAnalysis> * m_analyzers;  // 0x28
    GameCore::PlayerTypes m_owner;  // 0x30
    bool m_isUpdated;  // 0x34
};

} // namespace GameCore::AI
