#include "xp2/GameEffects/Requirements/CombatResultsUnitDied.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4a80
void CombatResultsUnitDied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4a80: ret
    */
    xp2::unimplemented(0x23b4a80);
}

// XP2 pending 0x2437050
CombatResultsUnitDied::~CombatResultsUnitDied() {
    /* XP2 assembly
    0x2437050: push   rbx
    0x2437051: mov    rbx,rdi
    0x2437054: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437059: mov    rdi,rbx
    0x243705c: pop    rbx
    0x243705d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437050);
}

// XP2 pending 0x25b1570
CombatResultsUnitDied::CombatResultsUnitDied() {
    /* XP2 assembly
    0x25b1570: push   rbx
    0x25b1571: mov    rbx,rdi
    0x25b1574: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b1579: mov    rax,QWORD PTR [rip+0x1555768]        # 3b06ce8 <vtable for GameEffects::Requirements::CombatResultsUnitDied+0xb0b40>
    0x25b1580: add    rax,0x10
    0x25b1584: mov    QWORD PTR [rbx],rax
    0x25b1587: pop    rbx
    0x25b1588: ret
    */
    xp2::unimplemented(0x25b1570);
}

} // namespace xp2::GameEffects::Requirements
