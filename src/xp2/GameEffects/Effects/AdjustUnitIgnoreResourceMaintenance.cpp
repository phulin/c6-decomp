#include "xp2/GameEffects/Effects/AdjustUnitIgnoreResourceMaintenance.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358930
void AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358930: push   rbx
    0x2358931: mov    rbx,rdi
    0x2358934: lea    rsi,[rip+0xb40710]        # 2e9904b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x391b>
    0x235893b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2358940: mov    rdi,rbx
    0x2358943: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x2358948: lea    rsi,[rip+0xb40720]        # 2e9906f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x393f>
    0x235894f: mov    rdi,rbx
    0x2358952: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2358957: lea    rsi,[rip+0xab24f8]        # 2e0ae56 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xb6>
    0x235895e: mov    rdi,rbx
    0x2358961: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2358966: lea    rsi,[rip+0xb40740]        # 2e990ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x397d>
    0x235896d: mov    rdi,rax
    0x2358970: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2358975: lea    rsi,[rip+0xb3f667]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x235897c: mov    rdi,rax
    0x235897f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2358984: lea    rsi,[rip+0xb40765]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x235898b: mov    rdi,rax
    0x235898e: pop    rbx
    0x235898f: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x2358930);
}

// XP2 pending 0x24331a0
AdjustUnitIgnoreResourceMaintenance::~AdjustUnitIgnoreResourceMaintenance() {
    /* XP2 assembly
    0x24331a0: push   rbx
    0x24331a1: mov    rbx,rdi
    0x24331a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331a9: mov    rdi,rbx
    0x24331ac: pop    rbx
    0x24331ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24331a0);
}

} // namespace xp2::GameEffects::Effects
