#include "xp2/GameEffects/Requirements/PlayerIsHuman.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2386120
const char * PlayerIsHuman::GetTypeName() {
    /* XP2 assembly
    0x2386120: lea    rax,[rip+0xb1690b]        # 2e9ca32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7302>
    0x2386127: ret
    */
    xp2::unimplemented(0x2386120);
}

// XP2 pending 0x2386130
void PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386130: ret
    */
    xp2::unimplemented(0x2386130);
}

// XP2 pending 0x2386280
// XP2 pending 0x2386300
PlayerIsHuman::~PlayerIsHuman() {
    /* XP2 assembly
    0x2386280: push   r15
    0x2386282: push   r14
    0x2386284: push   rbx
    0x2386285: mov    r15,rdi
    0x2386288: mov    rax,QWORD PTR [rip+0x1798ff9]        # 3b1f288 <vtable for GameEffects::Requirements::PlayerIsHuman+0xf1e48>
    0x238628f: add    rax,0x10
    0x2386293: mov    QWORD PTR [r15],rax
    0x2386296: lea    r14,[r15+0x88]
    0x238629d: mov    rdi,r14
    0x23862a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23862a5: lea    rbx,[r15+0x98]
    0x23862ac: mov    rdi,rbx
    0x23862af: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23862b4: mov    rdi,rbx
    0x23862b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862bc: mov    rdi,r14
    0x23862bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862c4: mov    rdi,r15
    0x23862c7: pop    rbx
    0x23862c8: pop    r14
    0x23862ca: pop    r15
    0x23862cc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23862d1: mov    rbx,rax
    0x23862d4: lea    rdi,[r15+0x98]
    0x23862db: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862e0: mov    rdi,r14
    0x23862e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862e8: mov    rdi,r15
    0x23862eb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23862f0: mov    rdi,rbx
    0x23862f3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2386300: push   rbx
    0x2386301: mov    rbx,rdi
    0x2386304: call   1e7cf80 <GameEffects::Requirements::PlayerIsHuman::~PlayerIsHuman()@plt>
    0x2386309: mov    rdi,rbx
    0x238630c: pop    rbx
    0x238630d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2386280);
}

} // namespace xp2::GameEffects::Requirements
