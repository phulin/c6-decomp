#include "xp2/GameEffects/IRequirementSet.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241d7d0
IRequirementSet::IRequirementSet() {
    /* XP2 assembly
    0x241d7d0: xorps  xmm0,xmm0
    0x241d7d3: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241d7d7: mov    rax,QWORD PTR [rip+0x16ee902]        # 3b0c0e0 <vtable for GameEffects::IRequirementSet+0x9bbd8>
    0x241d7de: add    rax,0x10
    0x241d7e2: mov    QWORD PTR [rdi],rax
    0x241d7e5: ret
    */
    xp2::unimplemented(0x241d7d0);
}

// XP2 pending 0x243a180
// XP2 pending 0x243a190
IRequirementSet::~IRequirementSet() {
    /* XP2 assembly
    0x243a180: add    rdi,0x8
    0x243a184: jmp    1f62650 <std::__1::weak_ptr<GameEffects::IRequirementSet>::~weak_ptr()@plt>
    */
    /* XP2 assembly
    0x243a190: ud2
    */
    xp2::unimplemented(0x243a180);
}

} // namespace xp2::GameEffects
