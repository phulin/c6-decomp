#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class CivicAnalyzer {
public:
    // XP2 declaration 0x202b490
    CivicAnalyzer();
    // XP2 declaration 0x202b4c0
    // DWARF: void Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers);
    // XP2 declaration 0x202b4d0
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2036270
    void ResetTurn();
    // XP2 declaration 0x203bc20
    virtual ~CivicAnalyzer();
    // XP2 declaration 0x203bd60
    bool IsUpdated() const;
private:
    xp2::Type<"Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
