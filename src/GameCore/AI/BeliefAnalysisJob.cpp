#include "GameCore/AI/BeliefAnalysisJob.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21723e0
BeliefAnalysisJob::BeliefAnalysisJob() = default;

// Linux XP2 RVA 0x2172410
void BeliefAnalysisJob::Initialize(Evaluations& evaluations) { m_evaluations = &evaluations; }

// XP2 pending 0x2172420
void BeliefAnalysisJob::Execute(const uint32_t threadId) {
    /* XP2 assembly
    0x2172420: push   r15
    0x2172422: push   r14
    0x2172424: push   rbx
    0x2172425: mov    r14,rdi
    0x2172428: mov    r15,QWORD PTR [r14+0x28]
    0x217242c: test   r15,r15
    0x217242f: je     2172461
    0x2172431: mov    rdi,r15
    0x2172434: call   1f80260 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2172439: mov    rbx,rax
    0x217243c: mov    rdi,r15
    0x217243f: call   1ea8890 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2172444: mov    r15,rax
    0x2172447: cmp    rbx,r15
    0x217244a: je     2172461
    0x217244c: nop    DWORD PTR [rax+0x0]
    0x2172450: mov    rdi,rbx
    0x2172453: call   1e66e10 <GameCore::AI::BeliefAnalysis::Execute(unsigned int)@plt>
    0x2172458: add    rbx,0x30
    0x217245c: cmp    r15,rbx
    0x217245f: jne    2172450
    0x2172461: mov    BYTE PTR [r14+0x30],0x1
    0x2172466: pop    rbx
    0x2172467: pop    r14
    0x2172469: pop    r15
    0x217246b: ret
    */
    xp2::unimplemented(0x2172420);
}

// Linux XP2 RVA 0x217a5d0
BeliefAnalysisJob::~BeliefAnalysisJob() = default;

// Linux XP2 RVA 0x21813e0
void BeliefAnalysisJob::ResetTurn() { m_isUpdated = false; }

} // namespace GameCore::AI
