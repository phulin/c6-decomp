#include "xp2/GameEffects/Requirements/PlayerFoundedNoReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23baef0
const char * PlayerFoundedNoReligion::GetTypeName() {
    /* XP2 assembly
    0x23baef0: lea    rax,[rip+0xae51d9]        # 2ea00d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa9a0>
    0x23baef7: ret
    */
    xp2::unimplemented(0x23baef0);
}

// XP2 pending 0x23baf00
void PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23baf00: ret
    */
    xp2::unimplemented(0x23baf00);
}

// XP2 pending 0x23bafc0
// XP2 pending 0x23bb020
PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    /* XP2 assembly
    0x23bafc0: push   r15
    0x23bafc2: push   r14
    0x23bafc4: push   rbx
    0x23bafc5: mov    rbx,rdi
    0x23bafc8: mov    rax,QWORD PTR [rip+0x1766c91]        # 3b21c60 <vtable for GameEffects::Requirements::PlayerFoundedNoReligion+0xee7e0>
    0x23bafcf: add    rax,0x10
    0x23bafd3: mov    QWORD PTR [rbx],rax
    0x23bafd6: lea    r14,[rbx+0x88]
    0x23bafdd: mov    rdi,r14
    0x23bafe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bafe5: mov    rdi,r14
    0x23bafe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bafed: mov    rdi,rbx
    0x23baff0: pop    rbx
    0x23baff1: pop    r14
    0x23baff3: pop    r15
    0x23baff5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23baffa: mov    r15,rax
    0x23baffd: mov    rdi,r14
    0x23bb000: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb005: mov    rdi,rbx
    0x23bb008: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb00d: mov    rdi,r15
    0x23bb010: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23bb020: push   rbx
    0x23bb021: mov    rbx,rdi
    0x23bb024: call   1f10680 <GameEffects::Requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion()@plt>
    0x23bb029: mov    rdi,rbx
    0x23bb02c: pop    rbx
    0x23bb02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23bafc0);
}

} // namespace xp2::GameEffects::Requirements
