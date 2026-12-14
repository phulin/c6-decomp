#include "xp2/GameEffects/Effects/AdjustPlayerPostCombatLoyalty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7a90
const char * AdjustPlayerPostCombatLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23a7a90: lea    rax,[rip+0xaf6ff2]        # 2e9ea89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9359>
    0x23a7a97: ret
    */
    xp2::unimplemented(0x23a7a90);
}

// XP2 pending 0x23a7aa0
void AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7aa0: push   r14
    0x23a7aa2: push   rbx
    0x23a7aa3: push   rax
    0x23a7aa4: mov    rbx,rdi
    0x23a7aa7: lea    rsi,[rip+0xaf7004]        # 2e9eab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9382>
    0x23a7aae: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a7ab3: mov    rdi,rbx
    0x23a7ab6: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a7abb: lea    rsi,[rip+0xaf700e]        # 2e9ead0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93a0>
    0x23a7ac2: mov    rdi,rbx
    0x23a7ac5: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a7aca: lea    rsi,[rip+0xaf10e5]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7ad1: mov    rdi,rbx
    0x23a7ad4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7ad9: lea    rsi,[rip+0xaf7027]        # 2e9eb07 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93d7>
    0x23a7ae0: mov    rdi,rax
    0x23a7ae3: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7ae8: lea    r14,[rip+0xbd89fd]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7aef: mov    rdi,rax
    0x23a7af2: mov    rsi,r14
    0x23a7af5: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7afa: xor    esi,esi
    0x23a7afc: mov    rdi,rax
    0x23a7aff: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7b04: lea    rsi,[rip+0xaf7032]        # 2e9eb3d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x940d>
    0x23a7b0b: mov    rdi,rbx
    0x23a7b0e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7b13: lea    rsi,[rip+0xaf702f]        # 2e9eb49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9419>
    0x23a7b1a: mov    rdi,rax
    0x23a7b1d: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7b22: lea    rsi,[rip+0xaf04ba]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a7b29: mov    rdi,rax
    0x23a7b2c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7b31: lea    rsi,[rip+0xaf5402]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23a7b38: mov    rdi,rax
    0x23a7b3b: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7b40: lea    rsi,[rip+0xaf7062]        # 2e9eba9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9479>
    0x23a7b47: mov    rdi,rbx
    0x23a7b4a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7b4f: lea    rsi,[rip+0xaf7067]        # 2e9ebbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x948d>
    0x23a7b56: mov    rdi,rax
    0x23a7b59: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7b5e: mov    rdi,rax
    0x23a7b61: mov    rsi,r14
    0x23a7b64: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7b69: xor    esi,esi
    0x23a7b6b: mov    rdi,rax
    0x23a7b6e: add    rsp,0x8
    0x23a7b72: pop    rbx
    0x23a7b73: pop    r14
    0x23a7b75: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23a7aa0);
}

// XP2 pending 0x2436310
AdjustPlayerPostCombatLoyalty::~AdjustPlayerPostCombatLoyalty() {
    /* XP2 assembly
    0x2436310: push   rbx
    0x2436311: mov    rbx,rdi
    0x2436314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436319: mov    rdi,rbx
    0x243631c: pop    rbx
    0x243631d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436310);
}

// XP2 pending 0x258f6d0
AdjustPlayerPostCombatLoyalty::AdjustPlayerPostCombatLoyalty() {
    /* XP2 assembly
    0x258f6d0: push   rbx
    0x258f6d1: mov    rbx,rdi
    0x258f6d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258f6d9: mov    rax,QWORD PTR [rip+0x157fe90]        # 3b0f570 <vtable for GameEffects::Effects::AdjustPlayerPostCombatLoyalty+0xbc3d8>
    0x258f6e0: add    rax,0x10
    0x258f6e4: mov    QWORD PTR [rbx],rax
    0x258f6e7: pop    rbx
    0x258f6e8: ret
    */
    xp2::unimplemented(0x258f6d0);
}

} // namespace xp2::GameEffects::Effects
