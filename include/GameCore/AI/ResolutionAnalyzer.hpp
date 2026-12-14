#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class ResolutionAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    ResolutionAnalyzer();
    // XP2 declaration 0x202b630
    // DWARF: void Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(std::vector<GameCore::AI::ResolutionAnalysis> & analyzers);
    // XP2 declaration 0x202b640
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x2036290
    void ResetTurn();
    ~ResolutionAnalyzer() override;
private:
    std::vector<GameCore::AI::ResolutionAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
