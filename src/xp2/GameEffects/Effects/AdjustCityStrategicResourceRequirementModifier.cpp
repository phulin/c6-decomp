#include "xp2/GameEffects/Effects/AdjustCityStrategicResourceRequirementModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf3c0
const char * AdjustCityStrategicResourceRequirementModifier::GetTypeName() {
    /* XP2 assembly
    0x23cf3c0: lea    rax,[rip+0xad300c]        # 2ea23d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcca3>
    0x23cf3c7: ret
    */
    xp2::unimplemented(0x23cf3c0);
}

// XP2 pending 0x23cf3d0
void AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf3d0: push   rbx
    0x23cf3d1: mov    rbx,rdi
    0x23cf3d4: lea    rsi,[rip+0xad3033]        # 2ea240e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xccde>
    0x23cf3db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23cf3e0: mov    rdi,rbx
    0x23cf3e3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23cf3e8: lea    rsi,[rip+0xad304e]        # 2ea243d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcd0d>
    0x23cf3ef: mov    rdi,rbx
    0x23cf3f2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23cf3f7: lea    rsi,[rip+0xac97b8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23cf3fe: mov    rdi,rbx
    0x23cf401: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23cf406: lea    rsi,[rip+0xad3079]        # 2ea2486 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcd56>
    0x23cf40d: mov    rdi,rax
    0x23cf410: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23cf415: lea    rsi,[rip+0xbb10d0]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23cf41c: mov    rdi,rax
    0x23cf41f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23cf424: xor    esi,esi
    0x23cf426: mov    rdi,rax
    0x23cf429: pop    rbx
    0x23cf42a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23cf3d0);
}

// XP2 pending 0x2437750
AdjustCityStrategicResourceRequirementModifier::~AdjustCityStrategicResourceRequirementModifier() {
    /* XP2 assembly
    0x2437750: push   rbx
    0x2437751: mov    rbx,rdi
    0x2437754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437759: mov    rdi,rbx
    0x243775c: pop    rbx
    0x243775d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437750);
}

// XP2 pending 0x25eda60
AdjustCityStrategicResourceRequirementModifier::AdjustCityStrategicResourceRequirementModifier() {
    /* XP2 assembly
    0x25eda60: push   rbx
    0x25eda61: mov    rbx,rdi
    0x25eda64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eda69: mov    rax,QWORD PTR [rip+0x1526f28]        # 3b14998 <vtable for GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier+0xbb8e0>
    0x25eda70: add    rax,0x10
    0x25eda74: mov    QWORD PTR [rbx],rax
    0x25eda77: pop    rbx
    0x25eda78: ret
    */
    xp2::unimplemented(0x25eda60);
}

} // namespace xp2::GameEffects::Effects
