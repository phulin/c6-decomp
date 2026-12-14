#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class BeliefAnalysisJob {
public:
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    // DWARF: void Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > & evaluations);
    void Initialize(std::vector<GameCore::AI::BeliefAnalysis> & evaluations);
    // XP2 declaration 0x2172420
    virtual void Execute(const uint32_t threadId);
    // XP2 declaration 0x217a5d0
    virtual ~BeliefAnalysisJob();
    // XP2 declaration 0x21813e0
    void ResetTurn();
private:
    std::vector<GameCore::AI::BeliefAnalysis> * m_evaluations;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
