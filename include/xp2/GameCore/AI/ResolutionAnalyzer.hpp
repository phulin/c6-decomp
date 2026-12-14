#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class ResolutionAnalyzer {
public:
    // XP2 declaration 0x202b600
    ResolutionAnalyzer();
    // XP2 declaration 0x202b630
    // DWARF: void Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers);
    // XP2 declaration 0x202b640
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2036290
    void ResetTurn();
    // XP2 declaration 0x203bc60
    virtual ~ResolutionAnalyzer();
private:
    xp2::Type<"Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
