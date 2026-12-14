#include "xp2/GameEffects/Requirements/CityIsOwnerCapitalContinent.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2377270
const char * CityIsOwnerCapitalContinent::GetTypeName() {
    /* XP2 assembly
    0x2377270: lea    rax,[rip+0xa9cd77]        # 2e13fee <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x253e>
    0x2377277: ret
    */
    xp2::unimplemented(0x2377270);
}

// XP2 pending 0x2377280
void CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377280: ret
    */
    xp2::unimplemented(0x2377280);
}

// XP2 pending 0x2377360
// XP2 pending 0x23773c0
CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x2377360: push   r15
    0x2377362: push   r14
    0x2377364: push   rbx
    0x2377365: mov    rbx,rdi
    0x2377368: mov    rax,QWORD PTR [rip+0x17aa521]        # 3b21890 <vtable for GameEffects::Requirements::CityIsOwnerCapitalContinent+0xf6dc0>
    0x237736f: add    rax,0x10
    0x2377373: mov    QWORD PTR [rbx],rax
    0x2377376: lea    r14,[rbx+0x88]
    0x237737d: mov    rdi,r14
    0x2377380: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2377385: mov    rdi,r14
    0x2377388: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237738d: mov    rdi,rbx
    0x2377390: pop    rbx
    0x2377391: pop    r14
    0x2377393: pop    r15
    0x2377395: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237739a: mov    r15,rax
    0x237739d: mov    rdi,r14
    0x23773a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23773a5: mov    rdi,rbx
    0x23773a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23773ad: mov    rdi,r15
    0x23773b0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23773c0: push   rbx
    0x23773c1: mov    rbx,rdi
    0x23773c4: call   1e3c4e0 <GameEffects::Requirements::CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent()@plt>
    0x23773c9: mov    rdi,rbx
    0x23773cc: pop    rbx
    0x23773cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2377360);
}

} // namespace xp2::GameEffects::Requirements
