#pragma once

#include "XP2/Types.hpp"
#include "Platform/Job.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class TechAnalyzer : public Platform::Job {
public:
    bool IsUpdated() const;
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    // DWARF: void Initialize(Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(std::vector<GameCore::AI::TechTreeAnalysis> & analyzers);
    // XP2 declaration 0x2184a10
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    ~TechAnalyzer() override;
    // XP2 declaration 0x2191740
    void ResetTurn();
private:
    std::vector<GameCore::AI::TechTreeAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
