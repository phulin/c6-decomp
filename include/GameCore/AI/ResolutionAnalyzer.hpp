#pragma once

#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"

namespace GameCore::AI {

class ResolutionAnalyzer : public Platform::Job {
    friend struct CultureLifetimeTest;
public:
    ResolutionAnalyzer();
    void Initialize(ResolutionAnalysis::Rows & analyzers);
    // XP2 declaration 0x202b640
    void Execute(const uint32_t nThreadID) override;
    void ResetTurn();
    ~ResolutionAnalyzer() override;
private:
    ResolutionAnalysis::Rows * m_analyzers;  // 0x28
    bool m_isUpdated;  // 0x30
};

} // namespace GameCore::AI
