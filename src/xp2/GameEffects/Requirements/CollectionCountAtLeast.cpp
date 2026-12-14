#include "xp2/GameEffects/Requirements/CollectionCountAtLeast.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2339120
void CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2339120: ret
    */
    xp2::unimplemented(0x2339120);
}

// XP2 pending 0x2430b40
CollectionCountAtLeast::~CollectionCountAtLeast() {
    /* XP2 assembly
    0x2430b40: push   rbx
    0x2430b41: mov    rbx,rdi
    0x2430b44: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b49: mov    rdi,rbx
    0x2430b4c: pop    rbx
    0x2430b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430b40);
}

// XP2 pending 0x24520d0
CollectionCountAtLeast::CollectionCountAtLeast() {
    /* XP2 assembly
    0x24520d0: push   rbx
    0x24520d1: mov    rbx,rdi
    0x24520d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24520d9: mov    rax,QWORD PTR [rip+0x16bd220]        # 3b0f300 <vtable for GameEffects::Requirements::CollectionCountAtLeast+0xd65e8>
    0x24520e0: add    rax,0x10
    0x24520e4: mov    QWORD PTR [rbx],rax
    0x24520e7: pop    rbx
    0x24520e8: ret
    */
    xp2::unimplemented(0x24520d0);
}

} // namespace xp2::GameEffects::Requirements
