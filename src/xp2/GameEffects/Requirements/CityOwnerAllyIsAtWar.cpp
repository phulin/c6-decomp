#include "xp2/GameEffects/Requirements/CityOwnerAllyIsAtWar.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b3f80
void CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3f80: ret
    */
    xp2::unimplemented(0x23b3f80);
}

// XP2 pending 0x23b41a0
// XP2 pending 0x23b4220
CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    /* XP2 assembly
    0x23b41a0: push   r15
    0x23b41a2: push   r14
    0x23b41a4: push   rbx
    0x23b41a5: mov    r15,rdi
    0x23b41a8: mov    rax,QWORD PTR [rip+0x176dd21]        # 3b21ed0 <vtable for GameEffects::Requirements::CityOwnerAllyIsAtWar+0xefa90>
    0x23b41af: add    rax,0x10
    0x23b41b3: mov    QWORD PTR [r15],rax
    0x23b41b6: lea    r14,[r15+0x88]
    0x23b41bd: mov    rdi,r14
    0x23b41c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b41c5: lea    rbx,[r15+0x98]
    0x23b41cc: mov    rdi,rbx
    0x23b41cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b41d4: mov    rdi,rbx
    0x23b41d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b41dc: mov    rdi,r14
    0x23b41df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b41e4: mov    rdi,r15
    0x23b41e7: pop    rbx
    0x23b41e8: pop    r14
    0x23b41ea: pop    r15
    0x23b41ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b41f1: mov    rbx,rax
    0x23b41f4: lea    rdi,[r15+0x98]
    0x23b41fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4200: mov    rdi,r14
    0x23b4203: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4208: mov    rdi,r15
    0x23b420b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4210: mov    rdi,rbx
    0x23b4213: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b4220: push   rbx
    0x23b4221: mov    rbx,rdi
    0x23b4224: call   1ee7990 <GameEffects::Requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar()@plt>
    0x23b4229: mov    rdi,rbx
    0x23b422c: pop    rbx
    0x23b422d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b41a0);
}

} // namespace xp2::GameEffects::Requirements
