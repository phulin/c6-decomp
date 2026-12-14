#include "xp2/GameEffects/Effects/GrantInfluenceToken.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236ba10
const char * GrantInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x236ba10: lea    rax,[rip+0xaa8003]        # 2e13a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f6a>
    0x236ba17: ret
    */
    xp2::unimplemented(0x236ba10);
}

// XP2 pending 0x236ba20
void GrantInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ba20: push   rax
    0x236ba21: lea    rsi,[rip+0xb2d18e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236ba28: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236ba2d: lea    rsi,[rip+0xc14ab8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236ba34: mov    rdi,rax
    0x236ba37: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236ba3c: mov    rdi,rax
    0x236ba3f: pop    rax
    0x236ba40: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236ba20);
}

// XP2 pending 0x2434650
GrantInfluenceToken::~GrantInfluenceToken() {
    /* XP2 assembly
    0x2434650: push   rbx
    0x2434651: mov    rbx,rdi
    0x2434654: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434659: mov    rdi,rbx
    0x243465c: pop    rbx
    0x243465d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434650);
}

// XP2 pending 0x24e91b0
GrantInfluenceToken::GrantInfluenceToken() {
    /* XP2 assembly
    0x24e91b0: push   rbx
    0x24e91b1: mov    rbx,rdi
    0x24e91b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e91b9: mov    rax,QWORD PTR [rip+0x1628378]        # 3b11538 <vtable for GameEffects::Effects::GrantInfluenceToken+0xc8c90>
    0x24e91c0: add    rax,0x10
    0x24e91c4: mov    QWORD PTR [rbx],rax
    0x24e91c7: pop    rbx
    0x24e91c8: ret
    */
    xp2::unimplemented(0x24e91b0);
}

} // namespace xp2::GameEffects::Effects
