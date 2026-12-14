#include "xp2/GameEffects/Effects/AdjustGrievanceGeneration.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d15e0
const char * AdjustGrievanceGeneration::GetTypeName() {
    /* XP2 assembly
    0x23d15e0: lea    rax,[rip+0xa41409]        # 2e129f0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf40>
    0x23d15e7: ret
    */
    xp2::unimplemented(0x23d15e0);
}

// XP2 pending 0x23d15f0
void AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d15f0: push   rax
    0x23d15f1: lea    rsi,[rip+0xac75be]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d15f8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d15fd: lea    rsi,[rip+0xbaeee8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d1604: mov    rdi,rax
    0x23d1607: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d160c: mov    rdi,rax
    0x23d160f: pop    rax
    0x23d1610: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23d15f0);
}

// XP2 pending 0x2437aa0
AdjustGrievanceGeneration::~AdjustGrievanceGeneration() {
    /* XP2 assembly
    0x2437aa0: push   rbx
    0x2437aa1: mov    rbx,rdi
    0x2437aa4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437aa9: mov    rdi,rbx
    0x2437aac: pop    rbx
    0x2437aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437aa0);
}

// XP2 pending 0x25f6330
AdjustGrievanceGeneration::AdjustGrievanceGeneration() {
    /* XP2 assembly
    0x25f6330: push   rbx
    0x25f6331: mov    rbx,rdi
    0x25f6334: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f6339: mov    rax,QWORD PTR [rip+0x151cad8]        # 3b12e18 <vtable for GameEffects::Effects::AdjustGrievanceGeneration+0xb8dd0>
    0x25f6340: add    rax,0x10
    0x25f6344: mov    QWORD PTR [rbx],rax
    0x25f6347: pop    rbx
    0x25f6348: ret
    */
    xp2::unimplemented(0x25f6330);
}

} // namespace xp2::GameEffects::Effects
