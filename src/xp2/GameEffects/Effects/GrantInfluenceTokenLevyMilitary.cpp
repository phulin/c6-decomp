#include "xp2/GameEffects/Effects/GrantInfluenceTokenLevyMilitary.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dcdf0
const char * GrantInfluenceTokenLevyMilitary::GetTypeName() {
    /* XP2 assembly
    0x23dcdf0: lea    rax,[rip+0xac76f4]        # 2ea44eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xedbb>
    0x23dcdf7: ret
    */
    xp2::unimplemented(0x23dcdf0);
}

// XP2 pending 0x23dce00
void GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dce00: push   rax
    0x23dce01: lea    rsi,[rip+0xabbdae]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23dce08: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23dce0d: lea    rsi,[rip+0xba36d8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23dce14: mov    rdi,rax
    0x23dce17: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23dce1c: mov    rdi,rax
    0x23dce1f: pop    rax
    0x23dce20: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23dce00);
}

// XP2 pending 0x2438b80
GrantInfluenceTokenLevyMilitary::~GrantInfluenceTokenLevyMilitary() {
    /* XP2 assembly
    0x2438b80: push   rbx
    0x2438b81: mov    rbx,rdi
    0x2438b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b89: mov    rdi,rbx
    0x2438b8c: pop    rbx
    0x2438b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438b80);
}

// XP2 pending 0x261efc0
GrantInfluenceTokenLevyMilitary::GrantInfluenceTokenLevyMilitary() {
    /* XP2 assembly
    0x261efc0: push   rbx
    0x261efc1: mov    rbx,rdi
    0x261efc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261efc9: mov    rax,QWORD PTR [rip+0x14f19d0]        # 3b109a0 <vtable for GameEffects::Effects::GrantInfluenceTokenLevyMilitary+0xb1cc8>
    0x261efd0: add    rax,0x10
    0x261efd4: mov    QWORD PTR [rbx],rax
    0x261efd7: pop    rbx
    0x261efd8: ret
    */
    xp2::unimplemented(0x261efc0);
}

} // namespace xp2::GameEffects::Effects
