#include "xp2/GameEffects/Effects/GrantRelic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236cf20
const char * GrantRelic::GetTypeName() {
    /* XP2 assembly
    0x236cf20: lea    rax,[rip+0xb2e2ed]        # 2e9b214 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ae4>
    0x236cf27: ret
    */
    xp2::unimplemented(0x236cf20);
}

// XP2 pending 0x236cf30
void GrantRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cf30: push   rax
    0x236cf31: lea    rsi,[rip+0xb2bc7e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236cf38: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cf3d: lea    rsi,[rip+0xc135a8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236cf44: mov    rdi,rax
    0x236cf47: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cf4c: mov    rdi,rax
    0x236cf4f: pop    rax
    0x236cf50: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236cf30);
}

// XP2 pending 0x2434860
GrantRelic::~GrantRelic() {
    /* XP2 assembly
    0x2434860: push   rbx
    0x2434861: mov    rbx,rdi
    0x2434864: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434869: mov    rdi,rbx
    0x243486c: pop    rbx
    0x243486d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434860);
}

// XP2 pending 0x24ee9e0
GrantRelic::GrantRelic() {
    /* XP2 assembly
    0x24ee9e0: push   rbx
    0x24ee9e1: mov    rbx,rdi
    0x24ee9e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ee9e9: mov    rax,QWORD PTR [rip+0x1622858]        # 3b11248 <vtable for GameEffects::Effects::GrantRelic+0xc7fe0>
    0x24ee9f0: add    rax,0x10
    0x24ee9f4: mov    QWORD PTR [rbx],rax
    0x24ee9f7: pop    rbx
    0x24ee9f8: ret
    */
    xp2::unimplemented(0x24ee9e0);
}

} // namespace xp2::GameEffects::Effects
