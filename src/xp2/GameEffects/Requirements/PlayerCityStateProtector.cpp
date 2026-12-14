#include "xp2/GameEffects/Requirements/PlayerCityStateProtector.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237c360
const char * PlayerCityStateProtector::GetTypeName() {
    /* XP2 assembly
    0x237c360: lea    rax,[rip+0xb1fd43]        # 2e9c0aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x697a>
    0x237c367: ret
    */
    xp2::unimplemented(0x237c360);
}

// XP2 pending 0x237c370
void PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c370: ret
    */
    xp2::unimplemented(0x237c370);
}

// XP2 pending 0x237c560
// XP2 pending 0x237c5c0
PlayerCityStateProtector::~PlayerCityStateProtector() {
    /* XP2 assembly
    0x237c560: push   r15
    0x237c562: push   r14
    0x237c564: push   rbx
    0x237c565: mov    rbx,rdi
    0x237c568: mov    rax,QWORD PTR [rip+0x1791079]        # 3b0d5e8 <vtable for GameEffects::Requirements::PlayerCityStateProtector+0xe1ba8>
    0x237c56f: add    rax,0x10
    0x237c573: mov    QWORD PTR [rbx],rax
    0x237c576: lea    r14,[rbx+0x98]
    0x237c57d: mov    rdi,r14
    0x237c580: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c585: mov    rdi,r14
    0x237c588: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c58d: mov    rdi,rbx
    0x237c590: pop    rbx
    0x237c591: pop    r14
    0x237c593: pop    r15
    0x237c595: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c59a: mov    r15,rax
    0x237c59d: mov    rdi,r14
    0x237c5a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c5a5: mov    rdi,rbx
    0x237c5a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c5ad: mov    rdi,r15
    0x237c5b0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237c5c0: push   rbx
    0x237c5c1: mov    rbx,rdi
    0x237c5c4: call   1e61470 <GameEffects::Requirements::PlayerCityStateProtector::~PlayerCityStateProtector()@plt>
    0x237c5c9: mov    rdi,rbx
    0x237c5cc: pop    rbx
    0x237c5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237c560);
}

} // namespace xp2::GameEffects::Requirements
