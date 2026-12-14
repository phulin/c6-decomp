#include "xp2/GameEffects/Requirements/CityFollowsReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2374d70
const char * CityFollowsReligion::GetTypeName() {
    /* XP2 assembly
    0x2374d70: lea    rax,[rip+0xa9f15e]        # 2e13ed5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2425>
    0x2374d77: ret
    */
    xp2::unimplemented(0x2374d70);
}

// XP2 pending 0x2374d80
void CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374d80: ret
    */
    xp2::unimplemented(0x2374d80);
}

// XP2 pending 0x2374e40
// XP2 pending 0x2374ea0
CityFollowsReligion::~CityFollowsReligion() {
    /* XP2 assembly
    0x2374e40: push   r15
    0x2374e42: push   r14
    0x2374e44: push   rbx
    0x2374e45: mov    rbx,rdi
    0x2374e48: mov    rax,QWORD PTR [rip+0x17ab5d1]        # 3b20420 <vtable for GameEffects::Requirements::CityFollowsReligion+0xf5f00>
    0x2374e4f: add    rax,0x10
    0x2374e53: mov    QWORD PTR [rbx],rax
    0x2374e56: lea    r14,[rbx+0x88]
    0x2374e5d: mov    rdi,r14
    0x2374e60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374e65: mov    rdi,r14
    0x2374e68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374e6d: mov    rdi,rbx
    0x2374e70: pop    rbx
    0x2374e71: pop    r14
    0x2374e73: pop    r15
    0x2374e75: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374e7a: mov    r15,rax
    0x2374e7d: mov    rdi,r14
    0x2374e80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374e85: mov    rdi,rbx
    0x2374e88: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374e8d: mov    rdi,r15
    0x2374e90: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2374ea0: push   rbx
    0x2374ea1: mov    rbx,rdi
    0x2374ea4: call   1e36340 <GameEffects::Requirements::CityFollowsReligion::~CityFollowsReligion()@plt>
    0x2374ea9: mov    rdi,rbx
    0x2374eac: pop    rbx
    0x2374ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2374e40);
}

} // namespace xp2::GameEffects::Requirements
