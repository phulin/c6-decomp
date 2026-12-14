#include "xp2/GameEffects/Requirements/AttackerPlotImprovementDefenseStrength.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2374150
void AttackerPlotImprovementDefenseStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374150: ret
    */
    xp2::unimplemented(0x2374150);
}

// XP2 pending 0x2374420
// XP2 pending 0x2374550
AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength() {
    /* XP2 assembly
    0x2374420: push   r15
    0x2374422: push   r14
    0x2374424: push   r13
    0x2374426: push   r12
    0x2374428: push   rbx
    0x2374429: mov    r13,rdi
    0x237442c: mov    rax,QWORD PTR [rip+0x179aeed]        # 3b0f320 <vtable for GameEffects::Requirements::AttackerPlotImprovementDefenseStrength+0xe5170>
    0x2374433: add    rax,0x10
    0x2374437: mov    QWORD PTR [r13+0x0],rax
    0x237443b: lea    r14,[r13+0xa0]
    0x2374442: mov    rdi,r14
    0x2374445: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237444a: lea    r15,[r13+0xb0]
    0x2374451: mov    rdi,r15
    0x2374454: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374459: lea    r12,[r13+0xc0]
    0x2374460: mov    rdi,r12
    0x2374463: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374468: lea    rbx,[r13+0xd0]
    0x237446f: mov    rdi,rbx
    0x2374472: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374477: mov    rdi,rbx
    0x237447a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237447f: mov    rdi,r12
    0x2374482: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374487: mov    rdi,r15
    0x237448a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237448f: mov    rdi,r14
    0x2374492: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374497: mov    rdi,r13
    0x237449a: pop    rbx
    0x237449b: pop    r12
    0x237449d: pop    r13
    0x237449f: pop    r14
    0x23744a1: pop    r15
    0x23744a3: jmp    1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x23744a8: mov    rbx,rax
    0x23744ab: lea    rdi,[r13+0xd0]
    0x23744b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744b7: lea    rdi,[r13+0xc0]
    0x23744be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744c3: lea    rdi,[r13+0xb0]
    0x23744ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744cf: mov    rdi,r14
    0x23744d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23744d7: mov    rdi,r13
    0x23744da: call   1f06480 <GameEffects::Requirements::AttackerPlotRequirement::~AttackerPlotRequirement()@plt>
    0x23744df: mov    rdi,rbx
    0x23744e2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2374550: push   rbx
    0x2374551: mov    rbx,rdi
    0x2374554: call   1ef8ec0 <GameEffects::Requirements::AttackerPlotImprovementDefenseStrength::~AttackerPlotImprovementDefenseStrength()@plt>
    0x2374559: mov    rdi,rbx
    0x237455c: pop    rbx
    0x237455d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2374420);
}

} // namespace xp2::GameEffects::Requirements
