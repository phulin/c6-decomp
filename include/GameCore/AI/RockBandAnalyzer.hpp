#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class RockBandAnalyzer {
public:
    // XP2 declaration 0x202b690
    RockBandAnalyzer();
    // XP2 declaration 0x202b6c0
    // DWARF: void Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner);
    void Initialize(std::vector<GameCore::AI::RockBandAnalysis> & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x20362a0
    void ResetTurn();
    // XP2 declaration 0x203bc80
    virtual ~RockBandAnalyzer();
private:
    std::vector<GameCore::AI::RockBandAnalysis> * m_analyzers;  // 0x28
    GameCore::PlayerTypes m_owner;  // 0x30
    bool m_isUpdated;  // 0x34
};

} // namespace GameCore::AI
