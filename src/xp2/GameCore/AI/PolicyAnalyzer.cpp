#include "xp2/GameCore/AI/PolicyAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fe7220
bool PolicyAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x1fe7220: mov    al,BYTE PTR [rdi+0x30]
    0x1fe7223: ret
    */
    xp2::unimplemented(0x1fe7220);
}

// XP2 pending 0x202b550
PolicyAnalyzer::PolicyAnalyzer() {
    /* XP2 assembly
    0x202b550: push   rbx
    0x202b551: mov    rbx,rdi
    0x202b554: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b559: mov    rax,QWORD PTR [rip+0x1ae66e0]        # 3b11c40 <vtable for GameCore::AI::PolicyAnalyzer+0x10a540>
    0x202b560: add    rax,0x10
    0x202b564: mov    QWORD PTR [rbx],rax
    0x202b567: mov    QWORD PTR [rbx+0x28],0x0
    0x202b56f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b573: pop    rbx
    0x202b574: ret
    */
    xp2::unimplemented(0x202b550);
}

// XP2 pending 0x202b580
void PolicyAnalyzer::Initialize(xp2::Type<"Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers) {
    /* XP2 assembly
    0x202b580: mov    QWORD PTR [rdi+0x28],rsi
    0x202b584: ret
    */
    xp2::unimplemented(0x202b580);
}

// XP2 pending 0x202b590
void PolicyAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x202b590: push   rbp
    0x202b591: push   r15
    0x202b593: push   r14
    0x202b595: push   rbx
    0x202b596: push   rax
    0x202b597: mov    r15d,esi
    0x202b59a: mov    r14,rdi
    0x202b59d: mov    rbp,QWORD PTR [r14+0x28]
    0x202b5a1: test   rbp,rbp
    0x202b5a4: je     202b5e5
    0x202b5a6: mov    rdi,rbp
    0x202b5a9: call   1e47590 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b5ae: mov    rbx,rax
    0x202b5b1: mov    rdi,rbp
    0x202b5b4: call   1fae1b0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b5b9: mov    rbp,rax
    0x202b5bc: cmp    rbx,rbp
    0x202b5bf: je     202b5e5
    0x202b5c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202b5d0: mov    rax,QWORD PTR [rbx]
    0x202b5d3: mov    rdi,rbx
    0x202b5d6: mov    esi,r15d
    0x202b5d9: call   QWORD PTR [rax+0x10]
    0x202b5dc: add    rbx,0x50
    0x202b5e0: cmp    rbp,rbx
    0x202b5e3: jne    202b5d0
    0x202b5e5: mov    BYTE PTR [r14+0x30],0x1
    0x202b5ea: add    rsp,0x8
    0x202b5ee: pop    rbx
    0x202b5ef: pop    r14
    0x202b5f1: pop    r15
    0x202b5f3: pop    rbp
    0x202b5f4: ret
    */
    xp2::unimplemented(0x202b590);
}

// XP2 pending 0x2036280
void PolicyAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036280: mov    BYTE PTR [rdi+0x30],0x0
    0x2036284: ret
    */
    xp2::unimplemented(0x2036280);
}

// XP2 pending 0x203bc40
PolicyAnalyzer::~PolicyAnalyzer() {
    /* XP2 assembly
    0x203bc40: push   rbx
    0x203bc41: mov    rbx,rdi
    0x203bc44: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc49: mov    rdi,rbx
    0x203bc4c: pop    rbx
    0x203bc4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203bc40);
}

} // namespace xp2::GameCore::AI
