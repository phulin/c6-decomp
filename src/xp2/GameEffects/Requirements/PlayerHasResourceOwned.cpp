#include "xp2/GameEffects/Requirements/PlayerHasResourceOwned.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23be400
const char * PlayerHasResourceOwned::GetTypeName() {
    /* XP2 assembly
    0x23be400: lea    rax,[rip+0xae1f37]        # 2ea033e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac0e>
    0x23be407: ret
    */
    xp2::unimplemented(0x23be400);
}

// XP2 pending 0x23be410
void PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be410: ret
    */
    xp2::unimplemented(0x23be410);
}

// XP2 pending 0x23be530
// XP2 pending 0x23be590
PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    /* XP2 assembly
    0x23be530: push   r15
    0x23be532: push   r14
    0x23be534: push   rbx
    0x23be535: mov    rbx,rdi
    0x23be538: mov    rax,QWORD PTR [rip+0x17614b1]        # 3b1f9f0 <vtable for GameEffects::Requirements::PlayerHasResourceOwned+0xeb940>
    0x23be53f: add    rax,0x10
    0x23be543: mov    QWORD PTR [rbx],rax
    0x23be546: lea    r14,[rbx+0x90]
    0x23be54d: mov    rdi,r14
    0x23be550: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be555: mov    rdi,r14
    0x23be558: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be55d: mov    rdi,rbx
    0x23be560: pop    rbx
    0x23be561: pop    r14
    0x23be563: pop    r15
    0x23be565: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be56a: mov    r15,rax
    0x23be56d: mov    rdi,r14
    0x23be570: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be575: mov    rdi,rbx
    0x23be578: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be57d: mov    rdi,r15
    0x23be580: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23be590: push   rbx
    0x23be591: mov    rbx,rdi
    0x23be594: call   1ef06d0 <GameEffects::Requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned()@plt>
    0x23be599: mov    rdi,rbx
    0x23be59c: pop    rbx
    0x23be59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23be530);
}

} // namespace xp2::GameEffects::Requirements
