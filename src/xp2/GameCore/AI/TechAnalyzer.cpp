#include "xp2/GameCore/AI/TechAnalyzer.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fe7210
bool TechAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x1fe7210: mov    al,BYTE PTR [rdi+0x30]
    0x1fe7213: ret
    */
    xp2::unimplemented(0x1fe7210);
}

// XP2 pending 0x21849d0
TechAnalyzer::TechAnalyzer() {
    /* XP2 assembly
    0x21849d0: push   rbx
    0x21849d1: mov    rbx,rdi
    0x21849d4: call   1f4b010 <Platform::Job::Job()@plt>
    0x21849d9: mov    rax,QWORD PTR [rip+0x1983810]        # 3b081f0 <vtable for GameCore::AI::TechAnalyzer+0xe8450>
    0x21849e0: add    rax,0x10
    0x21849e4: mov    QWORD PTR [rbx],rax
    0x21849e7: mov    QWORD PTR [rbx+0x28],0x0
    0x21849ef: mov    BYTE PTR [rbx+0x30],0x0
    0x21849f3: pop    rbx
    0x21849f4: ret
    */
    xp2::unimplemented(0x21849d0);
}

// XP2 pending 0x2184a00
void TechAnalyzer::Initialize(xp2::Type<"Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1, 0> >"> & analyzers) {
    /* XP2 assembly
    0x2184a00: mov    QWORD PTR [rdi+0x28],rsi
    0x2184a04: ret
    */
    xp2::unimplemented(0x2184a00);
}

// XP2 pending 0x2184a10
void TechAnalyzer::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x2184a10: push   r15
    0x2184a12: push   r14
    0x2184a14: push   rbx
    0x2184a15: mov    r14,rdi
    0x2184a18: mov    r15,QWORD PTR [r14+0x28]
    0x2184a1c: test   r15,r15
    0x2184a1f: je     2184a51
    0x2184a21: mov    rdi,r15
    0x2184a24: call   1ef55c0 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2184a29: mov    rbx,rax
    0x2184a2c: mov    rdi,r15
    0x2184a2f: call   1f24b90 <Types::Vector<GameCore::AI::TechTreeAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2184a34: mov    r15,rax
    0x2184a37: cmp    rbx,r15
    0x2184a3a: je     2184a51
    0x2184a3c: nop    DWORD PTR [rax+0x0]
    0x2184a40: mov    rdi,rbx
    0x2184a43: call   1f4e7d0 <GameCore::AI::TechTreeAnalysis::Evaluate()@plt>
    0x2184a48: add    rbx,0x50
    0x2184a4c: cmp    r15,rbx
    0x2184a4f: jne    2184a40
    0x2184a51: mov    BYTE PTR [r14+0x30],0x1
    0x2184a56: pop    rbx
    0x2184a57: pop    r14
    0x2184a59: pop    r15
    0x2184a5b: ret
    */
    xp2::unimplemented(0x2184a10);
}

// XP2 pending 0x218a3f0
void TechAnalyzer::SetUpdated() {
    /* XP2 assembly
    0x218a3f0: mov    BYTE PTR [rdi+0x30],0x1
    0x218a3f4: ret
    */
    xp2::unimplemented(0x218a3f0);
}

// XP2 pending 0x218a5d0
TechAnalyzer::~TechAnalyzer() {
    /* XP2 assembly
    0x218a5d0: push   rbx
    0x218a5d1: mov    rbx,rdi
    0x218a5d4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x218a5d9: mov    rdi,rbx
    0x218a5dc: pop    rbx
    0x218a5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x218a5d0);
}

// XP2 pending 0x2191740
void TechAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2191740: mov    BYTE PTR [rdi+0x30],0x0
    0x2191744: ret
    */
    xp2::unimplemented(0x2191740);
}

} // namespace xp2::GameCore::AI
