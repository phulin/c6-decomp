#include "xp2/GameEffects/Requirements/CollectionAllMet.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2338d10
void CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2338d10: ret
    */
    xp2::unimplemented(0x2338d10);
}

// XP2 pending 0x2430b00
CollectionAllMet::~CollectionAllMet() {
    /* XP2 assembly
    0x2430b00: push   rbx
    0x2430b01: mov    rbx,rdi
    0x2430b04: call   1e30e80 <GameEffects::Requirements::CollectionRequirement::~CollectionRequirement()@plt>
    0x2430b09: mov    rdi,rbx
    0x2430b0c: pop    rbx
    0x2430b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430b00);
}

// XP2 pending 0x2451030
CollectionAllMet::CollectionAllMet() {
    /* XP2 assembly
    0x2451030: push   rbx
    0x2451031: mov    rbx,rdi
    0x2451034: call   1f67b60 <GameEffects::Requirements::CollectionRequirement::CollectionRequirement()@plt>
    0x2451039: mov    rax,QWORD PTR [rip+0x16c75e8]        # 3b18628 <vtable for GameEffects::Requirements::CollectionAllMet+0xdfb30>
    0x2451040: add    rax,0x10
    0x2451044: mov    QWORD PTR [rbx],rax
    0x2451047: pop    rbx
    0x2451048: ret
    */
    xp2::unimplemented(0x2451030);
}

} // namespace xp2::GameEffects::Requirements
