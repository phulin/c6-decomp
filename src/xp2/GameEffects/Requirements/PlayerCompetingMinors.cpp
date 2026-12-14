#include "xp2/GameEffects/Requirements/PlayerCompetingMinors.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b8c20
const char * PlayerCompetingMinors::GetTypeName() {
    /* XP2 assembly
    0x23b8c20: lea    rax,[rip+0xae737c]        # 2e9ffa3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa873>
    0x23b8c27: ret
    */
    xp2::unimplemented(0x23b8c20);
}

// XP2 pending 0x23b8c30
void PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8c30: ret
    */
    xp2::unimplemented(0x23b8c30);
}

// XP2 pending 0x23b8d70
// XP2 pending 0x23b8dd0
PlayerCompetingMinors::~PlayerCompetingMinors() {
    /* XP2 assembly
    0x23b8d70: push   r15
    0x23b8d72: push   r14
    0x23b8d74: push   rbx
    0x23b8d75: mov    rbx,rdi
    0x23b8d78: mov    rax,QWORD PTR [rip+0x1769221]        # 3b21fa0 <vtable for GameEffects::Requirements::PlayerCompetingMinors+0xeef30>
    0x23b8d7f: add    rax,0x10
    0x23b8d83: mov    QWORD PTR [rbx],rax
    0x23b8d86: lea    r14,[rbx+0x90]
    0x23b8d8d: mov    rdi,r14
    0x23b8d90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8d95: mov    rdi,r14
    0x23b8d98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8d9d: mov    rdi,rbx
    0x23b8da0: pop    rbx
    0x23b8da1: pop    r14
    0x23b8da3: pop    r15
    0x23b8da5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8daa: mov    r15,rax
    0x23b8dad: mov    rdi,r14
    0x23b8db0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8db5: mov    rdi,rbx
    0x23b8db8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8dbd: mov    rdi,r15
    0x23b8dc0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b8dd0: push   rbx
    0x23b8dd1: mov    rbx,rdi
    0x23b8dd4: call   1f7dad0 <GameEffects::Requirements::PlayerCompetingMinors::~PlayerCompetingMinors()@plt>
    0x23b8dd9: mov    rdi,rbx
    0x23b8ddc: pop    rbx
    0x23b8ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b8d70);
}

} // namespace xp2::GameEffects::Requirements
