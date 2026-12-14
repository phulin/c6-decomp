#include "xp2/GameEffects/Effects/AdjustReligiousSpreadStrength.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353be0
const char * AdjustReligiousSpreadStrength::GetTypeName() {
    /* XP2 assembly
    0x2353be0: lea    rax,[rip+0xb44c6a]        # 2e98851 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3121>
    0x2353be7: ret
    */
    xp2::unimplemented(0x2353be0);
}

// XP2 pending 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353bf0: ret
    */
    xp2::unimplemented(0x2353bf0);
}

// XP2 pending 0x2432920
AdjustReligiousSpreadStrength::~AdjustReligiousSpreadStrength() {
    /* XP2 assembly
    0x2432920: push   rbx
    0x2432921: mov    rbx,rdi
    0x2432924: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432929: mov    rdi,rbx
    0x243292c: pop    rbx
    0x243292d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432920);
}

// XP2 pending 0x24aa460
AdjustReligiousSpreadStrength::AdjustReligiousSpreadStrength() {
    /* XP2 assembly
    0x24aa460: push   rbx
    0x24aa461: mov    rbx,rdi
    0x24aa464: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24aa469: mov    rax,QWORD PTR [rip+0x1676910]        # 3b20d80 <vtable for GameEffects::Effects::AdjustReligiousSpreadStrength+0xdfc78>
    0x24aa470: add    rax,0x10
    0x24aa474: mov    QWORD PTR [rbx],rax
    0x24aa477: pop    rbx
    0x24aa478: ret
    */
    xp2::unimplemented(0x24aa460);
}

} // namespace xp2::GameEffects::Effects
