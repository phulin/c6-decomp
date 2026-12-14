#include "xp2/GameEffects/Effects/AdjustUnitGreatPeoplePointsPerKill.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357cf0
const char * AdjustUnitGreatPeoplePointsPerKill::GetTypeName() {
    /* XP2 assembly
    0x2357cf0: lea    rax,[rip+0xb41195]        # 2e98e8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x375c>
    0x2357cf7: ret
    */
    xp2::unimplemented(0x2357cf0);
}

// XP2 pending 0x2357d00
void AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357d00: push   rbx
    0x2357d01: mov    rbx,rdi
    0x2357d04: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x2357d09: lea    rsi,[rip+0xb40ea6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2357d10: mov    rdi,rbx
    0x2357d13: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2357d18: lea    rsi,[rip+0xc287cd]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x2357d1f: mov    rdi,rax
    0x2357d22: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2357d27: lea    rsi,[rip+0xab3186]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x2357d2e: mov    rdi,rbx
    0x2357d31: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2357d36: lea    rsi,[rip+0xb409a0]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x2357d3d: mov    rdi,rax
    0x2357d40: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2357d45: lea    rsi,[rip+0xb4116b]        # 2e98eb7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3787>
    0x2357d4c: mov    rdi,rax
    0x2357d4f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2357d54: mov    rdi,rax
    0x2357d57: pop    rbx
    0x2357d58: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2357d00);
}

// XP2 pending 0x2433080
AdjustUnitGreatPeoplePointsPerKill::~AdjustUnitGreatPeoplePointsPerKill() {
    /* XP2 assembly
    0x2433080: push   rbx
    0x2433081: mov    rbx,rdi
    0x2433084: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433089: mov    rdi,rbx
    0x243308c: pop    rbx
    0x243308d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433080);
}

// XP2 pending 0x24bb2b0
AdjustUnitGreatPeoplePointsPerKill::AdjustUnitGreatPeoplePointsPerKill() {
    /* XP2 assembly
    0x24bb2b0: push   rbx
    0x24bb2b1: mov    rbx,rdi
    0x24bb2b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bb2b9: mov    rax,QWORD PTR [rip+0x16640f0]        # 3b1f3b0 <vtable for GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill+0xdc378>
    0x24bb2c0: add    rax,0x10
    0x24bb2c4: mov    QWORD PTR [rbx],rax
    0x24bb2c7: pop    rbx
    0x24bb2c8: ret
    */
    xp2::unimplemented(0x24bb2b0);
}

} // namespace xp2::GameEffects::Effects
