#include "xp2/GameCore/AI/CivicAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x202b490
CivicAnalyzer::CivicAnalyzer() {
    /* XP2 assembly
    0x202b490: push   rbx
    0x202b491: mov    rbx,rdi
    0x202b494: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b499: mov    rax,QWORD PTR [rip+0x1ae7bc8]        # 3b13068 <vtable for GameCore::AI::CivicAnalyzer+0x10b990>
    0x202b4a0: add    rax,0x10
    0x202b4a4: mov    QWORD PTR [rbx],rax
    0x202b4a7: mov    QWORD PTR [rbx+0x28],0x0
    0x202b4af: mov    BYTE PTR [rbx+0x30],0x0
    0x202b4b3: pop    rbx
    0x202b4b4: ret
    */
    xp2::unimplemented(0x202b490);
}

// XP2 pending 0x202b4c0
void CivicAnalyzer::Initialize(xp2::Type<"Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers) {
    /* XP2 assembly
    0x202b4c0: mov    QWORD PTR [rdi+0x28],rsi
    0x202b4c4: ret
    */
    xp2::unimplemented(0x202b4c0);
}

// XP2 pending 0x202b4d0
void CivicAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x202b4d0: push   r15
    0x202b4d2: push   r14
    0x202b4d4: push   rbx
    0x202b4d5: mov    r14,rdi
    0x202b4d8: mov    r15,QWORD PTR [r14+0x28]
    0x202b4dc: test   r15,r15
    0x202b4df: je     202b511
    0x202b4e1: mov    rdi,r15
    0x202b4e4: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b4e9: mov    rbx,rax
    0x202b4ec: mov    rdi,r15
    0x202b4ef: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b4f4: mov    r15,rax
    0x202b4f7: cmp    rbx,r15
    0x202b4fa: je     202b511
    0x202b4fc: nop    DWORD PTR [rax+0x0]
    0x202b500: mov    rdi,rbx
    0x202b503: call   1e938f0 <GameCore::AI::CivicAnalysis::Execute(unsigned int)@plt>
    0x202b508: add    rbx,0x50
    0x202b50c: cmp    r15,rbx
    0x202b50f: jne    202b500
    0x202b511: mov    BYTE PTR [r14+0x30],0x1
    0x202b516: pop    rbx
    0x202b517: pop    r14
    0x202b519: pop    r15
    0x202b51b: ret
    */
    xp2::unimplemented(0x202b4d0);
}

// XP2 pending 0x2036270
void CivicAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036270: mov    BYTE PTR [rdi+0x30],0x0
    0x2036274: ret
    */
    xp2::unimplemented(0x2036270);
}

// XP2 pending 0x203bc20
CivicAnalyzer::~CivicAnalyzer() {
    /* XP2 assembly
    0x203bc20: push   rbx
    0x203bc21: mov    rbx,rdi
    0x203bc24: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc29: mov    rdi,rbx
    0x203bc2c: pop    rbx
    0x203bc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203bc20);
}

// XP2 pending 0x203bd60
bool CivicAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x203bd60: mov    al,BYTE PTR [rdi+0x30]
    0x203bd63: ret
    */
    xp2::unimplemented(0x203bd60);
}

} // namespace xp2::GameCore::AI
