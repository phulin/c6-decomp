#include "xp2/GameEffects/Effects/AdjustGovernorIdentityPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5120
const char * AdjustGovernorIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23a5120: lea    rax,[rip+0xaf909f]        # 2e9e1c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a96>
    0x23a5127: ret
    */
    xp2::unimplemented(0x23a5120);
}

// XP2 pending 0x23a5130
void AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5130: push   r15
    0x23a5132: push   r14
    0x23a5134: push   r12
    0x23a5136: push   rbx
    0x23a5137: push   rax
    0x23a5138: mov    rbx,rdi
    0x23a513b: lea    rsi,[rip+0xaf90ad]        # 2e9e1ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8abf>
    0x23a5142: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a5147: mov    rdi,rbx
    0x23a514a: call   1fb6dc0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGovernorInterface>()@plt>
    0x23a514f: lea    rsi,[rip+0xaf90b8]        # 2e9e20e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ade>
    0x23a5156: mov    rdi,rbx
    0x23a5159: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a515e: lea    rsi,[rip+0xaf3a51]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a5165: mov    rdi,rbx
    0x23a5168: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a516d: lea    rsi,[rip+0xaf9101]        # 2e9e275 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b45>
    0x23a5174: mov    rdi,rax
    0x23a5177: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a517c: lea    rsi,[rip+0xbdb369]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a5183: mov    rdi,rax
    0x23a5186: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a518b: xor    esi,esi
    0x23a518d: mov    rdi,rax
    0x23a5190: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a5195: lea    rsi,[rip+0xaf910e]        # 2e9e2aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b7a>
    0x23a519c: mov    rdi,rbx
    0x23a519f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a51a4: lea    rsi,[rip+0xaf910e]        # 2e9e2b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b89>
    0x23a51ab: mov    rdi,rax
    0x23a51ae: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a51b3: lea    r14,[rip+0xaf2e29]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a51ba: mov    rdi,rax
    0x23a51bd: mov    rsi,r14
    0x23a51c0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a51c5: lea    r15,[rip+0xaf3f24]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23a51cc: mov    rdi,rax
    0x23a51cf: mov    rsi,r15
    0x23a51d2: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a51d7: lea    r12,[rip+0xaf9132]        # 2e9e310 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8be0>
    0x23a51de: mov    rdi,rbx
    0x23a51e1: mov    rsi,r12
    0x23a51e4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a51e9: lea    rsi,[rip+0xaf912e]        # 2e9e31e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8bee>
    0x23a51f0: mov    rdi,rax
    0x23a51f3: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a51f8: mov    rdi,rax
    0x23a51fb: mov    rsi,r14
    0x23a51fe: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a5203: mov    rdi,rax
    0x23a5206: mov    rsi,r15
    0x23a5209: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a520e: mov    rdi,rbx
    0x23a5211: mov    rsi,r12
    0x23a5214: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a5219: lea    rsi,[rip+0xaf9154]        # 2e9e374 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c44>
    0x23a5220: mov    rdi,rax
    0x23a5223: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a5228: mov    rdi,rax
    0x23a522b: mov    rsi,r14
    0x23a522e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a5233: mov    rdi,rax
    0x23a5236: mov    rsi,r15
    0x23a5239: add    rsp,0x8
    0x23a523d: pop    rbx
    0x23a523e: pop    r12
    0x23a5240: pop    r14
    0x23a5242: pop    r15
    0x23a5244: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23a5130);
}

// XP2 pending 0x2435e90
AdjustGovernorIdentityPressure::~AdjustGovernorIdentityPressure() {
    /* XP2 assembly
    0x2435e90: push   rbx
    0x2435e91: mov    rbx,rdi
    0x2435e94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e99: mov    rdi,rbx
    0x2435e9c: pop    rbx
    0x2435e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435e90);
}

// XP2 pending 0x25834d0
AdjustGovernorIdentityPressure::AdjustGovernorIdentityPressure() {
    /* XP2 assembly
    0x25834d0: push   rbx
    0x25834d1: mov    rbx,rdi
    0x25834d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25834d9: mov    rax,QWORD PTR [rip+0x158aae8]        # 3b0dfc8 <vtable for GameEffects::Effects::AdjustGovernorIdentityPressure+0xbc4d0>
    0x25834e0: add    rax,0x10
    0x25834e4: mov    QWORD PTR [rbx],rax
    0x25834e7: pop    rbx
    0x25834e8: ret
    */
    xp2::unimplemented(0x25834d0);
}

} // namespace xp2::GameEffects::Effects
