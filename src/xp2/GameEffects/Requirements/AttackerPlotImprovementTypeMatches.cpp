#include "xp2/GameEffects/Requirements/AttackerPlotImprovementTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2374650
void AttackerPlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374650: ret
    */
    xp2::unimplemented(0x2374650);
}

// XP2 pending 0x23747f0
// XP2 pending 0x2374870
AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches() {
    /* XP2 assembly
    0x23747f0: push   r15
    0x23747f2: push   r14
    0x23747f4: push   rbx
    0x23747f5: mov    r15,rdi
    0x23747f8: mov    rax,QWORD PTR [rip+0x179a0a1]        # 3b0e8a0 <vtable for GameEffects::Requirements::AttackerPlotImprovementTypeMatches+0xe4610>
    0x23747ff: add    rax,0x10
    0x2374803: mov    QWORD PTR [r15],rax
    0x2374806: lea    r14,[r15+0xa0]
    0x237480d: mov    rdi,r14
    0x2374810: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374815: lea    rbx,[r15+0xb0]
    0x237481c: mov    rdi,rbx
    0x237481f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374824: mov    rdi,rbx
    0x2374827: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237482c: mov    rdi,r14
    0x237482f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374834: mov    rdi,r15
    0x2374837: pop    rbx
    0x2374838: pop    r14
    0x237483a: pop    r15
    0x237483c: jmp    1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x2374841: mov    rbx,rax
    0x2374844: lea    rdi,[r15+0xb0]
    0x237484b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374850: mov    rdi,r14
    0x2374853: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374858: mov    rdi,r15
    0x237485b: call   1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x2374860: mov    rdi,rbx
    0x2374863: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2374870: push   rbx
    0x2374871: mov    rbx,rdi
    0x2374874: call   1ee03d0 <GameEffects::Requirements::AttackerPlotImprovementTypeMatches::~AttackerPlotImprovementTypeMatches()@plt>
    0x2374879: mov    rdi,rbx
    0x237487c: pop    rbx
    0x237487d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23747f0);
}

} // namespace xp2::GameEffects::Requirements
