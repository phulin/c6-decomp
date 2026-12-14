#include "xp2/GameEffects/Requirements/PlayerHasPantheon.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2384c80
const char * PlayerHasPantheon::GetTypeName() {
    /* XP2 assembly
    0x2384c80: lea    rax,[rip+0xa8f66b]        # 2e142f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2842>
    0x2384c87: ret
    */
    xp2::unimplemented(0x2384c80);
}

// XP2 pending 0x2384c90
void PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2384c90: push   rbx
    0x2384c91: mov    rbx,rdi
    0x2384c94: lea    rsi,[rip+0xb17c79]        # 2e9c914 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71e4>
    0x2384c9b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2384ca0: lea    rsi,[rip+0xb17c81]        # 2e9c928 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71f8>
    0x2384ca7: mov    rdi,rbx
    0x2384caa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2384caf: mov    rdi,rbx
    0x2384cb2: call   1f69010 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IBeliefInterface>()@plt>
    0x2384cb7: mov    rdi,rbx
    0x2384cba: pop    rbx
    0x2384cbb: jmp    1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    */
    xp2::unimplemented(0x2384c90);
}

// XP2 pending 0x2384d70
// XP2 pending 0x2384dd0
PlayerHasPantheon::~PlayerHasPantheon() {
    /* XP2 assembly
    0x2384d70: push   r15
    0x2384d72: push   r14
    0x2384d74: push   rbx
    0x2384d75: mov    rbx,rdi
    0x2384d78: mov    rax,QWORD PTR [rip+0x17918e1]        # 3b16660 <vtable for GameEffects::Requirements::PlayerHasPantheon+0xe9700>
    0x2384d7f: add    rax,0x10
    0x2384d83: mov    QWORD PTR [rbx],rax
    0x2384d86: lea    r14,[rbx+0x88]
    0x2384d8d: mov    rdi,r14
    0x2384d90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2384d95: mov    rdi,r14
    0x2384d98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384d9d: mov    rdi,rbx
    0x2384da0: pop    rbx
    0x2384da1: pop    r14
    0x2384da3: pop    r15
    0x2384da5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384daa: mov    r15,rax
    0x2384dad: mov    rdi,r14
    0x2384db0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384db5: mov    rdi,rbx
    0x2384db8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384dbd: mov    rdi,r15
    0x2384dc0: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2384dd0: push   rbx
    0x2384dd1: mov    rbx,rdi
    0x2384dd4: call   1ee9710 <GameEffects::Requirements::PlayerHasPantheon::~PlayerHasPantheon()@plt>
    0x2384dd9: mov    rdi,rbx
    0x2384ddc: pop    rbx
    0x2384ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2384d70);
}

} // namespace xp2::GameEffects::Requirements
