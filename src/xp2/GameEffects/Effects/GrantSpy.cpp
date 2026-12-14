#include "xp2/GameEffects/Effects/GrantSpy.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236d170
const char * GrantSpy::GetTypeName() {
    /* XP2 assembly
    0x236d170: lea    rax,[rip+0xaa6968]        # 2e13adf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x202f>
    0x236d177: ret
    */
    xp2::unimplemented(0x236d170);
}

// XP2 pending 0x236d180
void GrantSpy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d180: push   rax
    0x236d181: lea    rsi,[rip+0xb2ba2e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236d188: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236d18d: lea    rsi,[rip+0xc13358]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236d194: mov    rdi,rax
    0x236d197: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236d19c: mov    rdi,rax
    0x236d19f: pop    rax
    0x236d1a0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236d180);
}

// XP2 pending 0x2434880
GrantSpy::~GrantSpy() {
    /* XP2 assembly
    0x2434880: push   rbx
    0x2434881: mov    rbx,rdi
    0x2434884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434889: mov    rdi,rbx
    0x243488c: pop    rbx
    0x243488d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434880);
}

// XP2 pending 0x24eef40
GrantSpy::GrantSpy() {
    /* XP2 assembly
    0x24eef40: push   rbx
    0x24eef41: mov    rbx,rdi
    0x24eef44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eef49: mov    rax,QWORD PTR [rip+0x162b898]        # 3b1a7e8 <vtable for GameEffects::Effects::GrantSpy+0xd14e0>
    0x24eef50: add    rax,0x10
    0x24eef54: mov    QWORD PTR [rbx],rax
    0x24eef57: pop    rbx
    0x24eef58: ret
    */
    xp2::unimplemented(0x24eef40);
}

} // namespace xp2::GameEffects::Effects
