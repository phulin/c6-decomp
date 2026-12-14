#include "xp2/GameEffects/Requirements/PlayerAttackedContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b7f10
const char * PlayerAttackedContinent::GetTypeName() {
    /* XP2 assembly
    0x23b7f10: lea    rax,[rip+0xae7ff2]        # 2e9ff09 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa7d9>
    0x23b7f17: ret
    */
    xp2::unimplemented(0x23b7f10);
}

// XP2 pending 0x23b7f20
void PlayerAttackedContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7f20: ret
    */
    xp2::unimplemented(0x23b7f20);
}

// XP2 pending 0x23b7fe0
// XP2 pending 0x23b8040
PlayerAttackedContinent::~PlayerAttackedContinent() {
    /* XP2 assembly
    0x23b7fe0: push   r15
    0x23b7fe2: push   r14
    0x23b7fe4: push   rbx
    0x23b7fe5: mov    rbx,rdi
    0x23b7fe8: mov    rax,QWORD PTR [rip+0x1766841]        # 3b1e830 <vtable for GameEffects::Requirements::PlayerAttackedContinent+0xeba30>
    0x23b7fef: add    rax,0x10
    0x23b7ff3: mov    QWORD PTR [rbx],rax
    0x23b7ff6: lea    r14,[rbx+0x88]
    0x23b7ffd: mov    rdi,r14
    0x23b8000: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8005: mov    rdi,r14
    0x23b8008: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b800d: mov    rdi,rbx
    0x23b8010: pop    rbx
    0x23b8011: pop    r14
    0x23b8013: pop    r15
    0x23b8015: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b801a: mov    r15,rax
    0x23b801d: mov    rdi,r14
    0x23b8020: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8025: mov    rdi,rbx
    0x23b8028: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b802d: mov    rdi,r15
    0x23b8030: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b8040: push   rbx
    0x23b8041: mov    rbx,rdi
    0x23b8044: call   1e78ae0 <GameEffects::Requirements::PlayerAttackedContinent::~PlayerAttackedContinent()@plt>
    0x23b8049: mov    rdi,rbx
    0x23b804c: pop    rbx
    0x23b804d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b7fe0);
}

} // namespace xp2::GameEffects::Requirements
