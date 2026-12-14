#include "xp2/GameEffects/Effects/AdjustDistrictHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234a780
const char * AdjustDistrictHousing::GetTypeName() {
    /* XP2 assembly
    0x234a780: lea    rax,[rip+0xac7c1a]        # 2e123a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8f1>
    0x234a787: ret
    */
    xp2::unimplemented(0x234a780);
}

// XP2 pending 0x234a790
void AdjustDistrictHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a790: ret
    */
    xp2::unimplemented(0x234a790);
}

// XP2 pending 0x2431940
AdjustDistrictHousing::~AdjustDistrictHousing() {
    /* XP2 assembly
    0x2431940: push   rbx
    0x2431941: mov    rbx,rdi
    0x2431944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431949: mov    rdi,rbx
    0x243194c: pop    rbx
    0x243194d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431940);
}

// XP2 pending 0x24833f0
AdjustDistrictHousing::AdjustDistrictHousing() {
    /* XP2 assembly
    0x24833f0: push   rbx
    0x24833f1: mov    rbx,rdi
    0x24833f4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24833f9: mov    rax,QWORD PTR [rip+0x168e248]        # 3b11648 <vtable for GameEffects::Effects::AdjustDistrictHousing+0xd4c40>
    0x2483400: add    rax,0x10
    0x2483404: mov    QWORD PTR [rbx],rax
    0x2483407: pop    rbx
    0x2483408: ret
    */
    xp2::unimplemented(0x24833f0);
}

} // namespace xp2::GameEffects::Effects
