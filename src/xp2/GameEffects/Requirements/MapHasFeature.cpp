#include "xp2/GameEffects/Requirements/MapHasFeature.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237ad30
void MapHasFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ad30: ret
    */
    xp2::unimplemented(0x237ad30);
}

// XP2 pending 0x24350e0
MapHasFeature::~MapHasFeature() {
    /* XP2 assembly
    0x24350e0: push   rbx
    0x24350e1: mov    rbx,rdi
    0x24350e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24350e9: mov    rdi,rbx
    0x24350ec: pop    rbx
    0x24350ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24350e0);
}

// XP2 pending 0x2511de0
MapHasFeature::MapHasFeature() {
    /* XP2 assembly
    0x2511de0: push   rbx
    0x2511de1: mov    rbx,rdi
    0x2511de4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2511de9: mov    rax,QWORD PTR [rip+0x1608ce8]        # 3b1aad8 <vtable for GameEffects::Requirements::MapHasFeature+0xcee70>
    0x2511df0: add    rax,0x10
    0x2511df4: mov    QWORD PTR [rbx],rax
    0x2511df7: pop    rbx
    0x2511df8: ret
    */
    xp2::unimplemented(0x2511de0);
}

} // namespace xp2::GameEffects::Requirements
