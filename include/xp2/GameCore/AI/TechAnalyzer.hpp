#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class TechAnalyzer {
public:
    // XP2 declaration 0x1fe7210
    bool IsUpdated() const;
    // XP2 declaration 0x21849d0
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    // DWARF: void Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(xp2::Type<"Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers);
    // XP2 declaration 0x2184a10
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    // XP2 declaration 0x218a5d0
    virtual ~TechAnalyzer();
    // XP2 declaration 0x2191740
    void ResetTurn();
private:
    xp2::Type<"Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
