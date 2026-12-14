#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class GreatWorkAnalyzer {
public:
    // XP2 declaration 0x202b520
    GreatWorkAnalyzer();
    // XP2 declaration 0x203bca0
    virtual ~GreatWorkAnalyzer();
private:
    xp2::Type<"Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1, 0> >"> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace xp2::GameCore::AI
