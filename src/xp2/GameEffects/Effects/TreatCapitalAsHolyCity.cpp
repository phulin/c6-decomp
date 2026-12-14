#include "xp2/GameEffects/Effects/TreatCapitalAsHolyCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2371970
const char * TreatCapitalAsHolyCity::GetTypeName() {
    /* XP2 assembly
    0x2371970: lea    rax,[rip+0xb29f21]        # 2e9b898 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6168>
    0x2371977: ret
    */
    xp2::unimplemented(0x2371970);
}

// XP2 pending 0x2371980
void TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2371980: push   rax
    0x2371981: lea    rsi,[rip+0xab9b4d]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x2371988: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237198d: lea    rsi,[rip+0xb2664f]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x2371994: mov    rdi,rax
    0x2371997: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237199c: mov    rdi,rax
    0x237199f: pop    rax
    0x23719a0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x2371980);
}

// XP2 pending 0x2434dc0
TreatCapitalAsHolyCity::~TreatCapitalAsHolyCity() {
    /* XP2 assembly
    0x2434dc0: push   rbx
    0x2434dc1: mov    rbx,rdi
    0x2434dc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434dc9: mov    rdi,rbx
    0x2434dcc: pop    rbx
    0x2434dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434dc0);
}

// XP2 pending 0x24fad50
TreatCapitalAsHolyCity::TreatCapitalAsHolyCity() {
    /* XP2 assembly
    0x24fad50: push   rbx
    0x24fad51: mov    rbx,rdi
    0x24fad54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24fad59: mov    rax,QWORD PTR [rip+0x16102b8]        # 3b0b018 <vtable for GameEffects::Effects::TreatCapitalAsHolyCity+0xc06e0>
    0x24fad60: add    rax,0x10
    0x24fad64: mov    QWORD PTR [rbx],rax
    0x24fad67: pop    rbx
    0x24fad68: ret
    */
    xp2::unimplemented(0x24fad50);
}

} // namespace xp2::GameEffects::Effects
