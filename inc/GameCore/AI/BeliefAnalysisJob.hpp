#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class BeliefAnalysis; }

#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class BeliefAnalysisJob : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_evaluations;
    bool m_isUpdated;
public:
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    void Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations);
    // XP2 declaration 0x2172420
    virtual void Execute(const uint32 threadId);
    // XP2 declaration 0x21813e0
    void ResetTurn();
    bool IsUpdated() const;
    virtual ~BeliefAnalysisJob();
    BeliefAnalysisJob(const BeliefAnalysisJob&) = default;
    BeliefAnalysisJob(BeliefAnalysisJob&&) = default;
    BeliefAnalysisJob& operator=(const BeliefAnalysisJob&) = default;
    BeliefAnalysisJob& operator=(BeliefAnalysisJob&&) = default;
};

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x217a5d0
[[gnu::used]] inline BeliefAnalysisJob::~BeliefAnalysisJob() = default;

} // namespace GameCore::AI
