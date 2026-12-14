#include "xp2/GameEffects/Effects/GrantRandomCivicBoostByEra.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236c920
const char * GrantRandomCivicBoostByEra::GetTypeName() {
    /* XP2 assembly
    0x236c920: lea    rax,[rip+0xaa7191]        # 2e13ab8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2008>
    0x236c927: ret
    */
    xp2::unimplemented(0x236c920);
}

// XP2 pending 0x236c930
void GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c930: push   r15
    0x236c932: push   r14
    0x236c934: push   rbx
    0x236c935: mov    rbx,rdi
    0x236c938: lea    rsi,[rip+0xb2c277]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236c93f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c944: lea    rsi,[rip+0xc13ba1]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236c94b: mov    rdi,rax
    0x236c94e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c953: mov    rdi,rax
    0x236c956: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236c95b: lea    rsi,[rip+0xa9e603]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x236c962: mov    rdi,rbx
    0x236c965: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c96a: lea    r14,[rip+0xb2bd6c]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236c971: mov    rdi,rax
    0x236c974: mov    rsi,r14
    0x236c977: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c97c: lea    r15,[rip+0xb2e81c]        # 2e9b19f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a6f>
    0x236c983: mov    rdi,rax
    0x236c986: mov    rsi,r15
    0x236c989: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c98e: mov    rdi,rax
    0x236c991: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236c996: lea    rsi,[rip+0xa9e5d5]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x236c99d: mov    rdi,rbx
    0x236c9a0: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c9a5: mov    rdi,rax
    0x236c9a8: mov    rsi,r14
    0x236c9ab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c9b0: mov    rdi,rax
    0x236c9b3: mov    rsi,r15
    0x236c9b6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c9bb: mov    rdi,rax
    0x236c9be: pop    rbx
    0x236c9bf: pop    r14
    0x236c9c1: pop    r15
    0x236c9c3: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x236c930);
}

// XP2 pending 0x24347e0
GrantRandomCivicBoostByEra::~GrantRandomCivicBoostByEra() {
    /* XP2 assembly
    0x24347e0: push   rbx
    0x24347e1: mov    rbx,rdi
    0x24347e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24347e9: mov    rdi,rbx
    0x24347ec: pop    rbx
    0x24347ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24347e0);
}

// XP2 pending 0x24ed460
GrantRandomCivicBoostByEra::GrantRandomCivicBoostByEra() {
    /* XP2 assembly
    0x24ed460: push   rbx
    0x24ed461: mov    rbx,rdi
    0x24ed464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ed469: mov    rax,QWORD PTR [rip+0x1633948]        # 3b20db8 <vtable for GameEffects::Effects::GrantRandomCivicBoostByEra+0xd7dd0>
    0x24ed470: add    rax,0x10
    0x24ed474: mov    QWORD PTR [rbx],rax
    0x24ed477: pop    rbx
    0x24ed478: ret
    */
    xp2::unimplemented(0x24ed460);
}

} // namespace xp2::GameEffects::Effects
