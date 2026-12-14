#include "xp2/GameEffects/Effects/MapRemoveCliffsInDirection.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236f950
void MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f950: ret
    */
    xp2::unimplemented(0x236f950);
}

// XP2 pending 0x2434b40
MapRemoveCliffsInDirection::~MapRemoveCliffsInDirection() {
    /* XP2 assembly
    0x2434b40: push   rbx
    0x2434b41: mov    rbx,rdi
    0x2434b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b49: mov    rdi,rbx
    0x2434b4c: pop    rbx
    0x2434b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434b40);
}

// XP2 pending 0x24f4bb0
MapRemoveCliffsInDirection::MapRemoveCliffsInDirection() {
    /* XP2 assembly
    0x24f4bb0: push   rbx
    0x24f4bb1: mov    rbx,rdi
    0x24f4bb4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24f4bb9: mov    rax,QWORD PTR [rip+0x1613860]        # 3b08420 <vtable for GameEffects::Effects::MapRemoveCliffsInDirection+0xbe698>
    0x24f4bc0: add    rax,0x10
    0x24f4bc4: mov    QWORD PTR [rbx],rax
    0x24f4bc7: pop    rbx
    0x24f4bc8: ret
    */
    xp2::unimplemented(0x24f4bb0);
}

} // namespace xp2::GameEffects::Effects
