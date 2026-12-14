#include "xp2/GameEffects/Effects/AdjustUnitEnterForeignLands.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357040
const char * AdjustUnitEnterForeignLands::GetTypeName() {
    /* XP2 assembly
    0x2357040: lea    rax,[rip+0xb41c73]        # 2e98cba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x358a>
    0x2357047: ret
    */
    xp2::unimplemented(0x2357040);
}

// XP2 pending 0x2357050
void AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357050: ret
    */
    xp2::unimplemented(0x2357050);
}

// XP2 pending 0x2432e60
AdjustUnitEnterForeignLands::~AdjustUnitEnterForeignLands() {
    /* XP2 assembly
    0x2432e60: push   rbx
    0x2432e61: mov    rbx,rdi
    0x2432e64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432e69: mov    rdi,rbx
    0x2432e6c: pop    rbx
    0x2432e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432e60);
}

// XP2 pending 0x24b6770
AdjustUnitEnterForeignLands::AdjustUnitEnterForeignLands() {
    /* XP2 assembly
    0x24b6770: push   rbx
    0x24b6771: mov    rbx,rdi
    0x24b6774: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b6779: mov    rax,QWORD PTR [rip+0x1668a70]        # 3b1f1f0 <vtable for GameEffects::Effects::AdjustUnitEnterForeignLands+0xdca78>
    0x24b6780: add    rax,0x10
    0x24b6784: mov    QWORD PTR [rbx],rax
    0x24b6787: pop    rbx
    0x24b6788: ret
    */
    xp2::unimplemented(0x24b6770);
}

} // namespace xp2::GameEffects::Effects
