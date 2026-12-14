#include "xp2/GameEffects/Effects/AdjustGrievanceDecay.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d14d0
const char * AdjustGrievanceDecay::GetTypeName() {
    /* XP2 assembly
    0x23d14d0: lea    rax,[rip+0xad1712]        # 2ea2be9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4b9>
    0x23d14d7: ret
    */
    xp2::unimplemented(0x23d14d0);
}

// XP2 pending 0x23d14e0
void AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d14e0: push   rax
    0x23d14e1: lea    rsi,[rip+0xac76ce]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d14e8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d14ed: lea    rsi,[rip+0xbaeff8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d14f4: mov    rdi,rax
    0x23d14f7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d14fc: mov    rdi,rax
    0x23d14ff: pop    rax
    0x23d1500: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d14e0);
}

// XP2 pending 0x2437a80
AdjustGrievanceDecay::~AdjustGrievanceDecay() {
    /* XP2 assembly
    0x2437a80: push   rbx
    0x2437a81: mov    rbx,rdi
    0x2437a84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a89: mov    rdi,rbx
    0x2437a8c: pop    rbx
    0x2437a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437a80);
}

// XP2 pending 0x25f5dd0
AdjustGrievanceDecay::AdjustGrievanceDecay() {
    /* XP2 assembly
    0x25f5dd0: push   rbx
    0x25f5dd1: mov    rbx,rdi
    0x25f5dd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5dd9: mov    rax,QWORD PTR [rip+0x1519780]        # 3b0f560 <vtable for GameEffects::Effects::AdjustGrievanceDecay+0xb55b8>
    0x25f5de0: add    rax,0x10
    0x25f5de4: mov    QWORD PTR [rbx],rax
    0x25f5de7: pop    rbx
    0x25f5de8: ret
    */
    xp2::unimplemented(0x25f5dd0);
}

} // namespace xp2::GameEffects::Effects
