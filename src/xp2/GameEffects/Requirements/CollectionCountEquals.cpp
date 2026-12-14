#include "xp2/GameEffects/Requirements/CollectionCountEquals.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2339280
void CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2339280: ret
    */
    xp2::unimplemented(0x2339280);
}

// XP2 pending 0x2430b60
CollectionCountEquals::~CollectionCountEquals() {
    /* XP2 assembly
    0x2430b60: push   rbx
    0x2430b61: mov    rbx,rdi
    0x2430b64: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b69: mov    rdi,rbx
    0x2430b6c: pop    rbx
    0x2430b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430b60);
}

// XP2 pending 0x24528d0
CollectionCountEquals::CollectionCountEquals() {
    /* XP2 assembly
    0x24528d0: push   rbx
    0x24528d1: mov    rbx,rdi
    0x24528d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24528d9: mov    rax,QWORD PTR [rip+0x16b6988]        # 3b09268 <vtable for GameEffects::Requirements::CollectionCountEquals+0xd0460>
    0x24528e0: add    rax,0x10
    0x24528e4: mov    QWORD PTR [rbx],rax
    0x24528e7: pop    rbx
    0x24528e8: ret
    */
    xp2::unimplemented(0x24528d0);
}

} // namespace xp2::GameEffects::Requirements
