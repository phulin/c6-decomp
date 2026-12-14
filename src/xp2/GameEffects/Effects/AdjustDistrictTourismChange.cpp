#include "xp2/GameEffects/Effects/AdjustDistrictTourismChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234acf0
const char * AdjustDistrictTourismChange::GetTypeName() {
    /* XP2 assembly
    0x234acf0: lea    rax,[rip+0xb4ccc2]        # 2e979b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2289>
    0x234acf7: ret
    */
    xp2::unimplemented(0x234acf0);
}

// XP2 pending 0x234ad00
void AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ad00: ret
    */
    xp2::unimplemented(0x234ad00);
}

// XP2 pending 0x24319c0
AdjustDistrictTourismChange::~AdjustDistrictTourismChange() {
    /* XP2 assembly
    0x24319c0: push   rbx
    0x24319c1: mov    rbx,rdi
    0x24319c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24319c9: mov    rdi,rbx
    0x24319cc: pop    rbx
    0x24319cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24319c0);
}

// XP2 pending 0x2484970
AdjustDistrictTourismChange::AdjustDistrictTourismChange() {
    /* XP2 assembly
    0x2484970: push   rbx
    0x2484971: mov    rbx,rdi
    0x2484974: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484979: mov    rax,QWORD PTR [rip+0x1685a28]        # 3b0a3a8 <vtable for GameEffects::Effects::AdjustDistrictTourismChange+0xcd720>
    0x2484980: add    rax,0x10
    0x2484984: mov    QWORD PTR [rbx],rax
    0x2484987: pop    rbx
    0x2484988: ret
    */
    xp2::unimplemented(0x2484970);
}

} // namespace xp2::GameEffects::Effects
