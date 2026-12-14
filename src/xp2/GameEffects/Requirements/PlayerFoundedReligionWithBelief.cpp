#include "xp2/GameEffects/Requirements/PlayerFoundedReligionWithBelief.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237f1d0
const char * PlayerFoundedReligionWithBelief::GetTypeName() {
    /* XP2 assembly
    0x237f1d0: lea    rax,[rip+0xb1d33b]        # 2e9c512 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6de2>
    0x237f1d7: ret
    */
    xp2::unimplemented(0x237f1d0);
}

// XP2 pending 0x237f1e0
void PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f1e0: ret
    */
    xp2::unimplemented(0x237f1e0);
}

// XP2 pending 0x237f300
// XP2 pending 0x237f360
PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    /* XP2 assembly
    0x237f300: push   r15
    0x237f302: push   r14
    0x237f304: push   rbx
    0x237f305: mov    rbx,rdi
    0x237f308: mov    rax,QWORD PTR [rip+0x17873d9]        # 3b066e8 <vtable for GameEffects::Requirements::PlayerFoundedReligionWithBelief+0xda3b8>
    0x237f30f: add    rax,0x10
    0x237f313: mov    QWORD PTR [rbx],rax
    0x237f316: lea    r14,[rbx+0x90]
    0x237f31d: mov    rdi,r14
    0x237f320: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f325: mov    rdi,r14
    0x237f328: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f32d: mov    rdi,rbx
    0x237f330: pop    rbx
    0x237f331: pop    r14
    0x237f333: pop    r15
    0x237f335: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f33a: mov    r15,rax
    0x237f33d: mov    rdi,r14
    0x237f340: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f345: mov    rdi,rbx
    0x237f348: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f34d: mov    rdi,r15
    0x237f350: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x237f360: push   rbx
    0x237f361: mov    rbx,rdi
    0x237f364: call   1e64770 <GameEffects::Requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief()@plt>
    0x237f369: mov    rdi,rbx
    0x237f36c: pop    rbx
    0x237f36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237f300);
}

} // namespace xp2::GameEffects::Requirements
