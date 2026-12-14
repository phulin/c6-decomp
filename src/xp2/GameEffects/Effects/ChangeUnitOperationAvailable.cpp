#include "xp2/GameEffects/Effects/ChangeUnitOperationAvailable.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d97e0
const char * ChangeUnitOperationAvailable::GetTypeName() {
    /* XP2 assembly
    0x23d97e0: lea    rax,[rip+0xaca964]        # 2ea414b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea1b>
    0x23d97e7: ret
    */
    xp2::unimplemented(0x23d97e0);
}

// XP2 pending 0x23d97f0
void ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d97f0: ret
    */
    xp2::unimplemented(0x23d97f0);
}

// XP2 pending 0x2438830
ChangeUnitOperationAvailable::~ChangeUnitOperationAvailable() {
    /* XP2 assembly
    0x2438830: push   rbx
    0x2438831: mov    rbx,rdi
    0x2438834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438839: mov    rdi,rbx
    0x243883c: pop    rbx
    0x243883d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438830);
}

// XP2 pending 0x2617ef0
ChangeUnitOperationAvailable::ChangeUnitOperationAvailable() {
    /* XP2 assembly
    0x2617ef0: push   rbx
    0x2617ef1: mov    rbx,rdi
    0x2617ef4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2617ef9: mov    rax,QWORD PTR [rip+0x14f57d0]        # 3b0d6d0 <vtable for GameEffects::Effects::ChangeUnitOperationAvailable+0xaf818>
    0x2617f00: add    rax,0x10
    0x2617f04: mov    QWORD PTR [rbx],rax
    0x2617f07: pop    rbx
    0x2617f08: ret
    */
    xp2::unimplemented(0x2617ef0);
}

} // namespace xp2::GameEffects::Effects
