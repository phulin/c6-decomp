#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "Types/Vector.hpp"
#include "Platform/Job.hpp"

namespace GameCore::AI {

class BeliefAnalysisJob : public Platform::Job {
    using Evaluations = ::Types::Vector<BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0>>;
public:
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    // DWARF: void Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > & evaluations);
    void Initialize(Evaluations & evaluations);
    // XP2 declaration 0x2172420
    void Execute(std::uint32_t threadId) override;
    // XP2 declaration 0x217a5d0
    ~BeliefAnalysisJob() override;
    // XP2 declaration 0x21813e0
    void ResetTurn();
private:
    Evaluations* m_evaluations{};  // 0x28
    bool m_isUpdated{};  // 0x30
};

} // namespace GameCore::AI
