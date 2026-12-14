#include "xp2/GameEffects/Requirements/PlayerMountainCities.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c0e60
const char * PlayerMountainCities::GetTypeName() {
    /* XP2 assembly
    0x23c0e60: lea    rax,[rip+0xadf68e]        # 2ea04f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xadc5>
    0x23c0e67: ret
    */
    xp2::unimplemented(0x23c0e60);
}

// XP2 pending 0x23c0e70
void PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0e70: ret
    */
    xp2::unimplemented(0x23c0e70);
}

// XP2 pending 0x23c1220
// XP2 pending 0x23c12f0
PlayerMountainCities::~PlayerMountainCities() {
    /* XP2 assembly
    0x23c1220: push   r15
    0x23c1222: push   r14
    0x23c1224: push   r13
    0x23c1226: push   r12
    0x23c1228: push   rbx
    0x23c1229: mov    r13,rdi
    0x23c122c: mov    rax,QWORD PTR [rip+0x17548e5]        # 3b15b18 <vtable for GameEffects::Requirements::PlayerMountainCities+0xe1248>
    0x23c1233: add    rax,0x10
    0x23c1237: mov    QWORD PTR [r13+0x0],rax
    0x23c123b: lea    r14,[r13+0x88]
    0x23c1242: mov    rdi,r14
    0x23c1245: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c124a: lea    r15,[r13+0x98]
    0x23c1251: mov    rdi,r15
    0x23c1254: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1259: lea    r12,[r13+0xa8]
    0x23c1260: mov    rdi,r12
    0x23c1263: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1268: lea    rbx,[r13+0xb8]
    0x23c126f: mov    rdi,rbx
    0x23c1272: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1277: mov    rdi,rbx
    0x23c127a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c127f: mov    rdi,r12
    0x23c1282: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1287: mov    rdi,r15
    0x23c128a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c128f: mov    rdi,r14
    0x23c1292: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1297: mov    rdi,r13
    0x23c129a: pop    rbx
    0x23c129b: pop    r12
    0x23c129d: pop    r13
    0x23c129f: pop    r14
    0x23c12a1: pop    r15
    0x23c12a3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c12a8: mov    rbx,rax
    0x23c12ab: lea    rdi,[r13+0xb8]
    0x23c12b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12b7: lea    rdi,[r13+0xa8]
    0x23c12be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12c3: lea    rdi,[r13+0x98]
    0x23c12ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12cf: mov    rdi,r14
    0x23c12d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12d7: mov    rdi,r13
    0x23c12da: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c12df: mov    rdi,rbx
    0x23c12e2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c12f0: push   rbx
    0x23c12f1: mov    rbx,rdi
    0x23c12f4: call   1f2daa0 <GameEffects::Requirements::PlayerMountainCities::~PlayerMountainCities()@plt>
    0x23c12f9: mov    rdi,rbx
    0x23c12fc: pop    rbx
    0x23c12fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c1220);
}

} // namespace xp2::GameEffects::Requirements
