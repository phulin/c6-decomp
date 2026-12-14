#include "xp2/GameCore/AI/ResolutionAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x202b600
ResolutionAnalyzer::ResolutionAnalyzer() {
    /* XP2 assembly
    0x202b600: push   rbx
    0x202b601: mov    rbx,rdi
    0x202b604: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b609: mov    rax,QWORD PTR [rip+0x1adbd88]        # 3b07398 <vtable for GameCore::AI::ResolutionAnalyzer+0xffc70>
    0x202b610: add    rax,0x10
    0x202b614: mov    QWORD PTR [rbx],rax
    0x202b617: mov    QWORD PTR [rbx+0x28],0x0
    0x202b61f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b623: pop    rbx
    0x202b624: ret
    */
    xp2::unimplemented(0x202b600);
}

// XP2 pending 0x202b630
void ResolutionAnalyzer::Initialize(xp2::Type<"Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers) {
    /* XP2 assembly
    0x202b630: mov    QWORD PTR [rdi+0x28],rsi
    0x202b634: ret
    */
    xp2::unimplemented(0x202b630);
}

// XP2 pending 0x202b640
void ResolutionAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x202b640: push   r15
    0x202b642: push   r14
    0x202b644: push   rbx
    0x202b645: mov    r14,rdi
    0x202b648: mov    r15,QWORD PTR [r14+0x28]
    0x202b64c: test   r15,r15
    0x202b64f: je     202b681
    0x202b651: mov    rdi,r15
    0x202b654: call   1e3d470 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b659: mov    rbx,rax
    0x202b65c: mov    rdi,r15
    0x202b65f: call   1f4fb30 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b664: mov    r15,rax
    0x202b667: cmp    rbx,r15
    0x202b66a: je     202b681
    0x202b66c: nop    DWORD PTR [rax+0x0]
    0x202b670: mov    rdi,rbx
    0x202b673: call   1e2d9c0 <GameCore::AI::ResolutionAnalysis::Execute()@plt>
    0x202b678: add    rbx,0x20
    0x202b67c: cmp    r15,rbx
    0x202b67f: jne    202b670
    0x202b681: mov    BYTE PTR [r14+0x30],0x1
    0x202b686: pop    rbx
    0x202b687: pop    r14
    0x202b689: pop    r15
    0x202b68b: ret
    */
    xp2::unimplemented(0x202b640);
}

// XP2 pending 0x2036290
void ResolutionAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036290: mov    BYTE PTR [rdi+0x30],0x0
    0x2036294: ret
    */
    xp2::unimplemented(0x2036290);
}

// XP2 pending 0x203bc60
ResolutionAnalyzer::~ResolutionAnalyzer() {
    /* XP2 assembly
    0x203bc60: push   rbx
    0x203bc61: mov    rbx,rdi
    0x203bc64: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc69: mov    rdi,rbx
    0x203bc6c: pop    rbx
    0x203bc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203bc60);
}

} // namespace xp2::GameCore::AI
