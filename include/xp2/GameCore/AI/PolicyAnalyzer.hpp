#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class PolicyAnalyzer {
public:
    // XP2 declaration 0x1fe7220
    bool IsUpdated() const;
    // XP2 declaration 0x202b550
    PolicyAnalyzer();
    // XP2 declaration 0x202b580
    // DWARF: void Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers);
    // XP2 declaration 0x202b590
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2036280
    void ResetTurn();
    // XP2 declaration 0x203bc40
    virtual ~PolicyAnalyzer();
private:
    xp2::Type<"Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
