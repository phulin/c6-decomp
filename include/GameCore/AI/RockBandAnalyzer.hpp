#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"

namespace GameCore::AI {

class RockBandAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    RockBandAnalyzer();
    void Initialize(RockBandAnalysis::Rows & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    void Execute(const uint32_t nThreadID) override;
    void ResetTurn();
    ~RockBandAnalyzer() override;
private:
    RockBandAnalysis::Rows * m_analyzers;  // 0x28
    GameCore::PlayerTypes m_owner;  // 0x30
    bool m_isUpdated;  // 0x34
};

} // namespace GameCore::AI
