#include "xp2/GameEffects/Requirements/CityHasFeature.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2375e20
const char * CityHasFeature::GetTypeName() {
    /* XP2 assembly
    0x2375e20: lea    rax,[rip+0xb25cfd]        # 2e9bb24 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x63f4>
    0x2375e27: ret
    */
    xp2::unimplemented(0x2375e20);
}

// XP2 pending 0x2375e30
void CityHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2375e30: ret
    */
    xp2::unimplemented(0x2375e30);
}

// XP2 pending 0x2376190
// XP2 pending 0x2376280
CityHasFeature::~CityHasFeature() {
    /* XP2 assembly
    0x2376190: push   rbp
    0x2376191: push   r15
    0x2376193: push   r14
    0x2376195: push   r13
    0x2376197: push   r12
    0x2376199: push   rbx
    0x237619a: push   rax
    0x237619b: mov    rbx,rdi
    0x237619e: mov    rax,QWORD PTR [rip+0x17aa223]        # 3b203c8 <vtable for GameEffects::Requirements::CityHasFeature+0xf5b68>
    0x23761a5: add    rax,0x10
    0x23761a9: mov    QWORD PTR [rbx],rax
    0x23761ac: lea    r14,[rbx+0x90]
    0x23761b3: mov    rdi,r14
    0x23761b6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761bb: lea    r15,[rbx+0xa0]
    0x23761c2: mov    rdi,r15
    0x23761c5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761ca: lea    r12,[rbx+0xb0]
    0x23761d1: mov    rdi,r12
    0x23761d4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761d9: lea    r13,[rbx+0xc0]
    0x23761e0: mov    rdi,r13
    0x23761e3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761e8: lea    rbp,[rbx+0xd0]
    0x23761ef: mov    rdi,rbp
    0x23761f2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23761f7: mov    rdi,rbp
    0x23761fa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23761ff: mov    rdi,r13
    0x2376202: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376207: mov    rdi,r12
    0x237620a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237620f: mov    rdi,r15
    0x2376212: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376217: mov    rdi,r14
    0x237621a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237621f: mov    rdi,rbx
    0x2376222: add    rsp,0x8
    0x2376226: pop    rbx
    0x2376227: pop    r12
    0x2376229: pop    r13
    0x237622b: pop    r14
    0x237622d: pop    r15
    0x237622f: pop    rbp
    0x2376230: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376235: mov    rbp,rax
    0x2376238: lea    rdi,[rbx+0xd0]
    0x237623f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376244: lea    rdi,[rbx+0xc0]
    0x237624b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376250: lea    rdi,[rbx+0xb0]
    0x2376257: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237625c: lea    rdi,[rbx+0xa0]
    0x2376263: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376268: mov    rdi,r14
    0x237626b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376270: mov    rdi,rbx
    0x2376273: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376278: mov    rdi,rbp
    0x237627b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2376280: push   rbx
    0x2376281: mov    rbx,rdi
    0x2376284: call   1f93a30 <GameEffects::Requirements::CityHasFeature::~CityHasFeature()@plt>
    0x2376289: mov    rdi,rbx
    0x237628c: pop    rbx
    0x237628d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2376190);
}

} // namespace xp2::GameEffects::Requirements
