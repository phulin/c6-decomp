#include "xp2/GameEffects/Effects/NaturalWonderRelic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236fca0
const char * NaturalWonderRelic::GetTypeName() {
    /* XP2 assembly
    0x236fca0: lea    rax,[rip+0xb2b859]        # 2e9b500 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5dd0>
    0x236fca7: ret
    */
    xp2::unimplemented(0x236fca0);
}

// XP2 pending 0x236fcb0
void NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fcb0: push   rax
    0x236fcb1: lea    rsi,[rip+0xb28efe]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236fcb8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236fcbd: lea    rsi,[rip+0xc10828]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236fcc4: mov    rdi,rax
    0x236fcc7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236fccc: mov    rdi,rax
    0x236fccf: pop    rax
    0x236fcd0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236fcb0);
}

// XP2 pending 0x2434b60
NaturalWonderRelic::~NaturalWonderRelic() {
    /* XP2 assembly
    0x2434b60: push   rbx
    0x2434b61: mov    rbx,rdi
    0x2434b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b69: mov    rdi,rbx
    0x2434b6c: pop    rbx
    0x2434b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434b60);
}

// XP2 pending 0x24f5110
NaturalWonderRelic::NaturalWonderRelic() {
    /* XP2 assembly
    0x24f5110: push   rbx
    0x24f5111: mov    rbx,rdi
    0x24f5114: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5119: mov    rax,QWORD PTR [rip+0x1618c70]        # 3b0dd90 <vtable for GameEffects::Effects::NaturalWonderRelic+0xc3f78>
    0x24f5120: add    rax,0x10
    0x24f5124: mov    QWORD PTR [rbx],rax
    0x24f5127: pop    rbx
    0x24f5128: ret
    */
    xp2::unimplemented(0x24f5110);
}

} // namespace xp2::GameEffects::Effects
