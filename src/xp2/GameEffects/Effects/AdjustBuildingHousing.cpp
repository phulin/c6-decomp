#include "xp2/GameEffects/Effects/AdjustBuildingHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344ea0
const char * AdjustBuildingHousing::GetTypeName() {
    /* XP2 assembly
    0x2344ea0: lea    rax,[rip+0xaccd68]        # 2e11c0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15f>
    0x2344ea7: ret
    */
    xp2::unimplemented(0x2344ea0);
}

// XP2 pending 0x2344eb0
void AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344eb0: ret
    */
    xp2::unimplemented(0x2344eb0);
}

// XP2 pending 0x2431030
AdjustBuildingHousing::~AdjustBuildingHousing() {
    /* XP2 assembly
    0x2431030: push   rbx
    0x2431031: mov    rbx,rdi
    0x2431034: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431039: mov    rdi,rbx
    0x243103c: pop    rbx
    0x243103d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431030);
}

// XP2 pending 0x246e090
AdjustBuildingHousing::AdjustBuildingHousing() {
    /* XP2 assembly
    0x246e090: push   rbx
    0x246e091: mov    rbx,rdi
    0x246e094: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246e099: mov    rax,QWORD PTR [rip+0x16a68d0]        # 3b14970 <vtable for GameEffects::Effects::AdjustBuildingHousing+0xda658>
    0x246e0a0: add    rax,0x10
    0x246e0a4: mov    QWORD PTR [rbx],rax
    0x246e0a7: pop    rbx
    0x246e0a8: ret
    */
    xp2::unimplemented(0x246e090);
}

} // namespace xp2::GameEffects::Effects
