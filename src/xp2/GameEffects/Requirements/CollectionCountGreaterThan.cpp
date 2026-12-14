#include "xp2/GameEffects/Requirements/CollectionCountGreaterThan.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23393f0
void CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23393f0: ret
    */
    xp2::unimplemented(0x23393f0);
}

// XP2 pending 0x2430b80
CollectionCountGreaterThan::~CollectionCountGreaterThan() {
    /* XP2 assembly
    0x2430b80: push   rbx
    0x2430b81: mov    rbx,rdi
    0x2430b84: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b89: mov    rdi,rbx
    0x2430b8c: pop    rbx
    0x2430b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430b80);
}

// XP2 pending 0x24530d0
CollectionCountGreaterThan::CollectionCountGreaterThan() {
    /* XP2 assembly
    0x24530d0: push   rbx
    0x24530d1: mov    rbx,rdi
    0x24530d4: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x24530d9: mov    rax,QWORD PTR [rip+0x16b6f98]        # 3b0a078 <vtable for GameEffects::Requirements::CollectionCountGreaterThan+0xd1180>
    0x24530e0: add    rax,0x10
    0x24530e4: mov    QWORD PTR [rbx],rax
    0x24530e7: pop    rbx
    0x24530e8: ret
    */
    xp2::unimplemented(0x24530d0);
}

} // namespace xp2::GameEffects::Requirements
