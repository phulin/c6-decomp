#include "xp2/GameEffects/Effects/AdjustPlayerTourismFromNationalParks.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7f00
const char * AdjustPlayerTourismFromNationalParks::GetTypeName() {
    /* XP2 assembly
    0x23a7f00: lea    rax,[rip+0xaf6d71]        # 2e9ec78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9548>
    0x23a7f07: ret
    */
    xp2::unimplemented(0x23a7f00);
}

// XP2 pending 0x23a7f10
void AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7f10: push   rax
    0x23a7f11: lea    rsi,[rip+0xaf0c9e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7f18: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7f1d: lea    rsi,[rip+0xbd85c8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7f24: mov    rdi,rax
    0x23a7f27: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7f2c: mov    rdi,rax
    0x23a7f2f: pop    rax
    0x23a7f30: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23a7f10);
}

// XP2 pending 0x2436350
AdjustPlayerTourismFromNationalParks::~AdjustPlayerTourismFromNationalParks() {
    /* XP2 assembly
    0x2436350: push   rbx
    0x2436351: mov    rbx,rdi
    0x2436354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436359: mov    rdi,rbx
    0x243635c: pop    rbx
    0x243635d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436350);
}

// XP2 pending 0x2590190
AdjustPlayerTourismFromNationalParks::AdjustPlayerTourismFromNationalParks() {
    /* XP2 assembly
    0x2590190: push   rbx
    0x2590191: mov    rbx,rdi
    0x2590194: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2590199: mov    rax,QWORD PTR [rip+0x158e7c0]        # 3b1e960 <vtable for GameEffects::Effects::AdjustPlayerTourismFromNationalParks+0xcb688>
    0x25901a0: add    rax,0x10
    0x25901a4: mov    QWORD PTR [rbx],rax
    0x25901a7: pop    rbx
    0x25901a8: ret
    */
    xp2::unimplemented(0x2590190);
}

} // namespace xp2::GameEffects::Effects
