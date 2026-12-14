#pragma once

#include "XP2/Types.hpp"
#include "Platform/Job.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"

namespace GameCore::AI {

class TechAnalyzer : public Platform::Job {
    friend struct ImprovementTimingTest;
public:
    bool IsUpdated() const;
    TechAnalyzer();
    void Initialize(TechTreeAnalysis::Rows& analyzers);
    void Execute(const uint32_t nThreadID) override;
    void SetUpdated();
    ~TechAnalyzer() override;
    void ResetTurn();
private:
    TechTreeAnalysis::Rows* m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
