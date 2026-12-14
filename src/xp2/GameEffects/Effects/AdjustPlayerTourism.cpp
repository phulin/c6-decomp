#include "xp2/GameEffects/Effects/AdjustPlayerTourism.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350cf0
const char * AdjustPlayerTourism::GetTypeName() {
    /* XP2 assembly
    0x2350cf0: lea    rax,[rip+0xac1ffd]        # 2e12cf4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1244>
    0x2350cf7: ret
    */
    xp2::unimplemented(0x2350cf0);
}

// XP2 pending 0x2350d00
void AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350d00: push   rax
    0x2350d01: lea    rsi,[rip+0xb47eae]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2350d08: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2350d0d: lea    rsi,[rip+0xc2f7d8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2350d14: mov    rdi,rax
    0x2350d17: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2350d1c: mov    rdi,rax
    0x2350d1f: pop    rax
    0x2350d20: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2350d00);
}

// XP2 pending 0x2432450
AdjustPlayerTourism::~AdjustPlayerTourism() {
    /* XP2 assembly
    0x2432450: push   rbx
    0x2432451: mov    rbx,rdi
    0x2432454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432459: mov    rdi,rbx
    0x243245c: pop    rbx
    0x243245d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432450);
}

// XP2 pending 0x249e580
AdjustPlayerTourism::AdjustPlayerTourism() {
    /* XP2 assembly
    0x249e580: push   rbx
    0x249e581: mov    rbx,rdi
    0x249e584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249e589: mov    rax,QWORD PTR [rip+0x1674248]        # 3b127d8 <vtable for GameEffects::Effects::AdjustPlayerTourism+0xd2bf0>
    0x249e590: add    rax,0x10
    0x249e594: mov    QWORD PTR [rbx],rax
    0x249e597: pop    rbx
    0x249e598: ret
    */
    xp2::unimplemented(0x249e580);
}

} // namespace xp2::GameEffects::Effects
