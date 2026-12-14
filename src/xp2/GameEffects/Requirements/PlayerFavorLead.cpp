#include "xp2/GameEffects/Requirements/PlayerFavorLead.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2af0
const char * PlayerFavorLead::GetTypeName() {
    /* XP2 assembly
    0x23f2af0: lea    rax,[rip+0xab2948]        # 2ea543f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd0f>
    0x23f2af7: ret
    */
    xp2::unimplemented(0x23f2af0);
}

// XP2 pending 0x23f2b00
void PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2b00: ret
    */
    xp2::unimplemented(0x23f2b00);
}

// XP2 pending 0x23f2ca0
// XP2 pending 0x23f2d00
PlayerFavorLead::~PlayerFavorLead() {
    /* XP2 assembly
    0x23f2ca0: push   r15
    0x23f2ca2: push   r14
    0x23f2ca4: push   rbx
    0x23f2ca5: mov    rbx,rdi
    0x23f2ca8: mov    rax,QWORD PTR [rip+0x172b611]        # 3b1e2c0 <vtable for GameEffects::Requirements::PlayerFavorLead+0xe6390>
    0x23f2caf: add    rax,0x10
    0x23f2cb3: mov    QWORD PTR [rbx],rax
    0x23f2cb6: lea    r14,[rbx+0x90]
    0x23f2cbd: mov    rdi,r14
    0x23f2cc0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f2cc5: mov    rdi,r14
    0x23f2cc8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2ccd: mov    rdi,rbx
    0x23f2cd0: pop    rbx
    0x23f2cd1: pop    r14
    0x23f2cd3: pop    r15
    0x23f2cd5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f2cda: mov    r15,rax
    0x23f2cdd: mov    rdi,r14
    0x23f2ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2ce5: mov    rdi,rbx
    0x23f2ce8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f2ced: mov    rdi,r15
    0x23f2cf0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23f2d00: push   rbx
    0x23f2d01: mov    rbx,rdi
    0x23f2d04: call   1eb7f60 <GameEffects::Requirements::PlayerFavorLead::~PlayerFavorLead()@plt>
    0x23f2d09: mov    rdi,rbx
    0x23f2d0c: pop    rbx
    0x23f2d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23f2ca0);
}

} // namespace xp2::GameEffects::Requirements
