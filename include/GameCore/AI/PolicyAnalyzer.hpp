#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include <vector>

namespace GameCore::AI {

class PolicyAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    bool IsUpdated() const;
    PolicyAnalyzer();
    // XP2 declaration 0x202b580
    // DWARF: void Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(std::vector<GameCore::AI::PolicyAnalysis> & analyzers);
    // XP2 declaration 0x202b590
    void Execute(const uint32_t nThreadID) override;
    // XP2 declaration 0x2036280
    void ResetTurn();
    ~PolicyAnalyzer() override;
private:
    std::vector<GameCore::AI::PolicyAnalysis> * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
