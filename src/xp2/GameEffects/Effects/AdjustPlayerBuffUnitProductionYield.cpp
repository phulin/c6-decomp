#include "xp2/GameEffects/Effects/AdjustPlayerBuffUnitProductionYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2e10
const char * AdjustPlayerBuffUnitProductionYield::GetTypeName() {
    /* XP2 assembly
    0x23d2e10: lea    rax,[rip+0xa3f72d]        # 2e12544 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa94>
    0x23d2e17: ret
    */
    xp2::unimplemented(0x23d2e10);
}

// XP2 pending 0x23d2e20
void AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2e20: push   rbx
    0x23d2e21: mov    rbx,rdi
    0x23d2e24: lea    rsi,[rip+0xad016c]        # 2ea2f97 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd867>
    0x23d2e2b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d2e30: lea    rsi,[rip+0xad0184]        # 2ea2fbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd88b>
    0x23d2e37: mov    rdi,rbx
    0x23d2e3a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d2e3f: lea    rsi,[rip+0xac42ce]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23d2e46: mov    rdi,rbx
    0x23d2e49: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d2e4e: lea    rsi,[rip+0xad00ce]        # 2ea2f23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd7f3>
    0x23d2e55: mov    rdi,rax
    0x23d2e58: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d2e5d: lea    rsi,[rip+0xbacbf9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d2e64: mov    rdi,rax
    0x23d2e67: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d2e6c: lea    rsi,[rip+0xad00f4]        # 2ea2f67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd837>
    0x23d2e73: mov    rdi,rax
    0x23d2e76: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23d2e7b: lea    rsi,[rip+0xac5d34]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d2e82: mov    rdi,rbx
    0x23d2e85: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d2e8a: lea    rsi,[rip+0xad01a7]        # 2ea3038 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd908>
    0x23d2e91: mov    rdi,rax
    0x23d2e94: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d2e99: lea    rsi,[rip+0xbad64c]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d2ea0: mov    rdi,rax
    0x23d2ea3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d2ea8: xor    esi,esi
    0x23d2eaa: mov    rdi,rax
    0x23d2ead: pop    rbx
    0x23d2eae: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23d2e20);
}

// XP2 pending 0x2437d20
AdjustPlayerBuffUnitProductionYield::~AdjustPlayerBuffUnitProductionYield() {
    /* XP2 assembly
    0x2437d20: push   rbx
    0x2437d21: mov    rbx,rdi
    0x2437d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d29: mov    rdi,rbx
    0x2437d2c: pop    rbx
    0x2437d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437d20);
}

// XP2 pending 0x25fcf10
AdjustPlayerBuffUnitProductionYield::AdjustPlayerBuffUnitProductionYield() {
    /* XP2 assembly
    0x25fcf10: push   rbx
    0x25fcf11: mov    rbx,rdi
    0x25fcf14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fcf19: mov    rax,QWORD PTR [rip+0x15177e0]        # 3b14700 <vtable for GameEffects::Effects::AdjustPlayerBuffUnitProductionYield+0xb9a38>
    0x25fcf20: add    rax,0x10
    0x25fcf24: mov    QWORD PTR [rbx],rax
    0x25fcf27: pop    rbx
    0x25fcf28: ret
    */
    xp2::unimplemented(0x25fcf10);
}

} // namespace xp2::GameEffects::Effects
