#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"

namespace GameCore::AI {

class CivicAnalyzer : public Platform::Job {
    friend struct ImprovementTimingTest;
    friend struct CultureLifetimeTest;
public:
    CivicAnalyzer();
    void Initialize(CivicAnalysis::Rows& analyzers);
    void Execute(const uint32_t nThreadID) override;
    void ResetTurn();
    ~CivicAnalyzer() override;
    bool IsUpdated() const;
private:
    CivicAnalysis::Rows* m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
