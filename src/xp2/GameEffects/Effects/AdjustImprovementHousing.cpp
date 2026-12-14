#include "xp2/GameEffects/Effects/AdjustImprovementHousing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d730
const char * AdjustImprovementHousing::GetTypeName() {
    /* XP2 assembly
    0x234d730: lea    rax,[rip+0xac5015]        # 2e1274c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc9c>
    0x234d737: ret
    */
    xp2::unimplemented(0x234d730);
}

// XP2 pending 0x234d740
void AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d740: ret
    */
    xp2::unimplemented(0x234d740);
}

// XP2 pending 0x2431ec0
AdjustImprovementHousing::~AdjustImprovementHousing() {
    /* XP2 assembly
    0x2431ec0: push   rbx
    0x2431ec1: mov    rbx,rdi
    0x2431ec4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ec9: mov    rdi,rbx
    0x2431ecc: pop    rbx
    0x2431ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431ec0);
}

// XP2 pending 0x2490620
AdjustImprovementHousing::AdjustImprovementHousing() {
    /* XP2 assembly
    0x2490620: push   rbx
    0x2490621: mov    rbx,rdi
    0x2490624: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2490629: mov    rax,QWORD PTR [rip+0x16781b8]        # 3b087e8 <vtable for GameEffects::Effects::AdjustImprovementHousing+0xca580>
    0x2490630: add    rax,0x10
    0x2490634: mov    QWORD PTR [rbx],rax
    0x2490637: pop    rbx
    0x2490638: ret
    */
    xp2::unimplemented(0x2490620);
}

} // namespace xp2::GameEffects::Effects
