#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"

namespace GameCore::AI {

class PolicyAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    bool IsUpdated() const;
    PolicyAnalyzer();
    // DWARF: void Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers);
    void Initialize(PolicyAnalysis::Rows & analyzers);
    void Execute(const uint32_t nThreadID) override;
    void ResetTurn();
    ~PolicyAnalyzer() override;
private:
    PolicyAnalysis::Rows * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
