#include "xp2/GameEffects/Requirements/CityHasBuilding.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23753d0
const char * CityHasBuilding::GetTypeName() {
    /* XP2 assembly
    0x23753d0: lea    rax,[rip+0xa9eb20]        # 2e13ef7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2447>
    0x23753d7: ret
    */
    xp2::unimplemented(0x23753d0);
}

// XP2 pending 0x23753e0
void CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23753e0: ret
    */
    xp2::unimplemented(0x23753e0);
}

// XP2 pending 0x2375620
// XP2 pending 0x23756d0
CityHasBuilding::~CityHasBuilding() {
    /* XP2 assembly
    0x2375620: push   r15
    0x2375622: push   r14
    0x2375624: push   r12
    0x2375626: push   rbx
    0x2375627: push   rax
    0x2375628: mov    r12,rdi
    0x237562b: mov    rax,QWORD PTR [rip+0x17a7a26]        # 3b1d058 <vtable for GameEffects::Requirements::CityHasBuilding+0xf2998>
    0x2375632: add    rax,0x10
    0x2375636: mov    QWORD PTR [r12],rax
    0x237563a: lea    r14,[r12+0x90]
    0x2375642: mov    rdi,r14
    0x2375645: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237564a: lea    r15,[r12+0xa0]
    0x2375652: mov    rdi,r15
    0x2375655: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237565a: lea    rbx,[r12+0xb0]
    0x2375662: mov    rdi,rbx
    0x2375665: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237566a: mov    rdi,rbx
    0x237566d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2375672: mov    rdi,r15
    0x2375675: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237567a: mov    rdi,r14
    0x237567d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2375682: mov    rdi,r12
    0x2375685: add    rsp,0x8
    0x2375689: pop    rbx
    0x237568a: pop    r12
    0x237568c: pop    r14
    0x237568e: pop    r15
    0x2375690: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2375695: mov    rbx,rax
    0x2375698: lea    rdi,[r12+0xb0]
    0x23756a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756a5: lea    rdi,[r12+0xa0]
    0x23756ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756b2: mov    rdi,r14
    0x23756b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23756ba: mov    rdi,r12
    0x23756bd: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23756c2: mov    rdi,rbx
    0x23756c5: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23756d0: push   rbx
    0x23756d1: mov    rbx,rdi
    0x23756d4: call   1f40fb0 <GameEffects::Requirements::CityHasBuilding::~CityHasBuilding()@plt>
    0x23756d9: mov    rdi,rbx
    0x23756dc: pop    rbx
    0x23756dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2375620);
}

} // namespace xp2::GameEffects::Requirements
