#include "xp2/GameEffects/Effects/AdjustPlayerPostPillageLoyalty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7d20
const char * AdjustPlayerPostPillageLoyalty::GetTypeName() {
    /* XP2 assembly
    0x23a7d20: lea    rax,[rip+0xaf6ed0]        # 2e9ebf7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94c7>
    0x23a7d27: ret
    */
    xp2::unimplemented(0x23a7d20);
}

// XP2 pending 0x23a7d30
void AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7d30: push   rbx
    0x23a7d31: mov    rbx,rdi
    0x23a7d34: lea    rsi,[rip+0xaf6ee6]        # 2e9ec21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x94f1>
    0x23a7d3b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a7d40: mov    rdi,rbx
    0x23a7d43: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x23a7d48: lea    rsi,[rip+0xaf6ef1]        # 2e9ec40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9510>
    0x23a7d4f: mov    rdi,rbx
    0x23a7d52: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a7d57: lea    rsi,[rip+0xaf0e58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a7d5e: mov    rdi,rbx
    0x23a7d61: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7d66: lea    rsi,[rip+0xaf6d9a]        # 2e9eb07 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x93d7>
    0x23a7d6d: mov    rdi,rax
    0x23a7d70: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7d75: lea    rsi,[rip+0xbd8770]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a7d7c: mov    rdi,rax
    0x23a7d7f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7d84: xor    esi,esi
    0x23a7d86: mov    rdi,rax
    0x23a7d89: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a7d8e: lea    rsi,[rip+0xaf6da8]        # 2e9eb3d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x940d>
    0x23a7d95: mov    rdi,rbx
    0x23a7d98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a7d9d: lea    rsi,[rip+0xaf6da5]        # 2e9eb49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9419>
    0x23a7da4: mov    rdi,rax
    0x23a7da7: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a7dac: lea    rsi,[rip+0xaf0230]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a7db3: mov    rdi,rax
    0x23a7db6: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a7dbb: lea    rsi,[rip+0xaf5178]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23a7dc2: mov    rdi,rax
    0x23a7dc5: pop    rbx
    0x23a7dc6: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23a7d30);
}

// XP2 pending 0x2436330
AdjustPlayerPostPillageLoyalty::~AdjustPlayerPostPillageLoyalty() {
    /* XP2 assembly
    0x2436330: push   rbx
    0x2436331: mov    rbx,rdi
    0x2436334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436339: mov    rdi,rbx
    0x243633c: pop    rbx
    0x243633d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436330);
}

// XP2 pending 0x258fc30
AdjustPlayerPostPillageLoyalty::AdjustPlayerPostPillageLoyalty() {
    /* XP2 assembly
    0x258fc30: push   rbx
    0x258fc31: mov    rbx,rdi
    0x258fc34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258fc39: mov    rax,QWORD PTR [rip+0x1578b08]        # 3b08748 <vtable for GameEffects::Effects::AdjustPlayerPostPillageLoyalty+0xb5510>
    0x258fc40: add    rax,0x10
    0x258fc44: mov    QWORD PTR [rbx],rax
    0x258fc47: pop    rbx
    0x258fc48: ret
    */
    xp2::unimplemented(0x258fc30);
}

} // namespace xp2::GameEffects::Effects
