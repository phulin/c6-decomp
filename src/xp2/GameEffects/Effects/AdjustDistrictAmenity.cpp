#include "xp2/GameEffects/Effects/AdjustDistrictAmenity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a1a0
const char * AdjustDistrictAmenity::GetTypeName() {
    /* XP2 assembly
    0x234a1a0: lea    rax,[rip+0xac81b0]        # 2e12357 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8a7>
    0x234a1a7: ret
    */
    xp2::unimplemented(0x234a1a0);
}

// XP2 pending 0x234a1b0
void AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a1b0: ret
    */
    xp2::unimplemented(0x234a1b0);
}

// XP2 pending 0x2431880
AdjustDistrictAmenity::~AdjustDistrictAmenity() {
    /* XP2 assembly
    0x2431880: push   rbx
    0x2431881: mov    rbx,rdi
    0x2431884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431889: mov    rdi,rbx
    0x243188c: pop    rbx
    0x243188d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431880);
}

// XP2 pending 0x24813b0
AdjustDistrictAmenity::AdjustDistrictAmenity() {
    /* XP2 assembly
    0x24813b0: push   rbx
    0x24813b1: mov    rbx,rdi
    0x24813b4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24813b9: mov    rax,QWORD PTR [rip+0x168d088]        # 3b0e448 <vtable for GameEffects::Effects::AdjustDistrictAmenity+0xd1e00>
    0x24813c0: add    rax,0x10
    0x24813c4: mov    QWORD PTR [rbx],rax
    0x24813c7: pop    rbx
    0x24813c8: ret
    */
    xp2::unimplemented(0x24813b0);
}

} // namespace xp2::GameEffects::Effects
