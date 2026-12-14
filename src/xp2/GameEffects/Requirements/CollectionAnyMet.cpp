#include "xp2/GameEffects/Requirements/CollectionAnyMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2338f60
void CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338f60: ret
    */
    xp2::unimplemented(0x2338f60);
}

// XP2 pending 0x2430b20
CollectionAnyMet::~CollectionAnyMet() {
    /* XP2 assembly
    0x2430b20: push   rbx
    0x2430b21: mov    rbx,rdi
    0x2430b24: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b29: mov    rdi,rbx
    0x2430b2c: pop    rbx
    0x2430b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430b20);
}

// XP2 pending 0x24518d0
CollectionAnyMet::CollectionAnyMet() {
    /* XP2 assembly
    0x24518d0: push   rbx
    0x24518d1: mov    rbx,rdi
    0x24518d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24518d9: mov    rax,QWORD PTR [rip+0x16be5c8]        # 3b0fea8 <vtable for GameEffects::Requirements::CollectionAnyMet+0xd7280>
    0x24518e0: add    rax,0x10
    0x24518e4: mov    QWORD PTR [rbx],rax
    0x24518e7: pop    rbx
    0x24518e8: ret
    */
    xp2::unimplemented(0x24518d0);
}

} // namespace xp2::GameEffects::Requirements
