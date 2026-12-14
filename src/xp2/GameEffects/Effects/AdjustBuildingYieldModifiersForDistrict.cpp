#include "xp2/GameEffects/Effects/AdjustBuildingYieldModifiersForDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2230
const char * AdjustBuildingYieldModifiersForDistrict::GetTypeName() {
    /* XP2 assembly
    0x23a2230: lea    rax,[rip+0xa6fa63]        # 2e11c9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea>
    0x23a2237: ret
    */
    xp2::unimplemented(0x23a2230);
}

// XP2 pending 0x23a2240
void AdjustBuildingYieldModifiersForDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2240: ret
    */
    xp2::unimplemented(0x23a2240);
}

// XP2 pending 0x2435950
AdjustBuildingYieldModifiersForDistrict::~AdjustBuildingYieldModifiersForDistrict() {
    /* XP2 assembly
    0x2435950: push   rbx
    0x2435951: mov    rbx,rdi
    0x2435954: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435959: mov    rdi,rbx
    0x243595c: pop    rbx
    0x243595d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435950);
}

// XP2 pending 0x25761d0
AdjustBuildingYieldModifiersForDistrict::AdjustBuildingYieldModifiersForDistrict() {
    /* XP2 assembly
    0x25761d0: push   rbx
    0x25761d1: mov    rbx,rdi
    0x25761d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25761d9: mov    rax,QWORD PTR [rip+0x1593a10]        # 3b09bf0 <vtable for GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict+0xb9938>
    0x25761e0: add    rax,0x10
    0x25761e4: mov    QWORD PTR [rbx],rax
    0x25761e7: pop    rbx
    0x25761e8: ret
    */
    xp2::unimplemented(0x25761d0);
}

} // namespace xp2::GameEffects::Effects
