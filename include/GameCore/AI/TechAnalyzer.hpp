#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class TechAnalyzer {
public:
    // XP2 declaration 0x1fe7210
    bool IsUpdated() const;
    // XP2 declaration 0x21849d0
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    // DWARF: void Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(std::vector<GameCore::AI::TechTreeAnalysis> & analyzers);
    // XP2 declaration 0x2184a10
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    // XP2 declaration 0x218a5d0
    virtual ~TechAnalyzer();
    // XP2 declaration 0x2191740
    void ResetTurn();
private:
    std::vector<GameCore::AI::TechTreeAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
