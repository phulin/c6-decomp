#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class BeliefAnalysisJob {
public:
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    // DWARF: void Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > & evaluations);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> >"> & evaluations);
    // XP2 declaration 0x2172420
    virtual void Execute(const uint32_t threadId);
    // XP2 declaration 0x217a5d0
    virtual ~BeliefAnalysisJob();
    // XP2 declaration 0x21813e0
    void ResetTurn();
private:
    xp2::Type<"Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_evaluations;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
