#include "xp2/GameCore/AI/BeliefAnalysisJob.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21723e0
BeliefAnalysisJob::BeliefAnalysisJob() {
    /* XP2 assembly
    0x21723e0: push   rbx
    0x21723e1: mov    rbx,rdi
    0x21723e4: call   1f4b010 <Platform::Job::Job()@plt>
    0x21723e9: mov    rax,QWORD PTR [rip+0x19a8ad0]        # 3b1aec0 <vtable for GameCore::AI::BeliefAnalysisJob+0xfbfd0>
    0x21723f0: add    rax,0x10
    0x21723f4: mov    QWORD PTR [rbx],rax
    0x21723f7: mov    QWORD PTR [rbx+0x28],0x0
    0x21723ff: mov    BYTE PTR [rbx+0x30],0x0
    0x2172403: pop    rbx
    0x2172404: ret
    */
    xp2::unimplemented(0x21723e0);
}

// XP2 pending 0x2172410
void BeliefAnalysisJob::Initialize(xp2::Type<"Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> >"> & evaluations) {
    /* XP2 assembly
    0x2172410: mov    QWORD PTR [rdi+0x28],rsi
    0x2172414: ret
    */
    xp2::unimplemented(0x2172410);
}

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

// XP2 pending 0x217a5d0
BeliefAnalysisJob::~BeliefAnalysisJob() {
    /* XP2 assembly
    0x217a5d0: push   rbx
    0x217a5d1: mov    rbx,rdi
    0x217a5d4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x217a5d9: mov    rdi,rbx
    0x217a5dc: pop    rbx
    0x217a5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x217a5d0);
}

// XP2 pending 0x21813e0
void BeliefAnalysisJob::ResetTurn() {
    /* XP2 assembly
    0x21813e0: mov    BYTE PTR [rdi+0x30],0x0
    0x21813e4: ret
    */
    xp2::unimplemented(0x21813e0);
}

} // namespace xp2::GameCore::AI
