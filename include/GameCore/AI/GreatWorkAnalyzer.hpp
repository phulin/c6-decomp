#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class GreatWorkAnalyzer {
public:
    // XP2 declaration 0x202b520
    GreatWorkAnalyzer();
    // XP2 declaration 0x203bca0
    virtual ~GreatWorkAnalyzer();
private:
    std::vector<GameCore::AI::GreatWorkCollectionAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
