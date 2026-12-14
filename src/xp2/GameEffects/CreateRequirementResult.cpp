#include "xp2/GameEffects/CreateRequirementResult.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2338c60
CreateRequirementResult::CreateRequirementResult(GameEffects::CreateRequirementResultCode code) {
    /* XP2 assembly
    0x2338c60: mov    DWORD PTR [rdi],esi
    0x2338c62: xorps  xmm0,xmm0
    0x2338c65: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2338c69: ret
    */
    xp2::unimplemented(0x2338c60);
}

// XP2 pending 0x2338c70
CreateRequirementResult::CreateRequirementResult(GameEffects::CreateRequirementResultCode code, GameEffects::RequirementReference requirement) {
    /* XP2 assembly
    0x2338c70: mov    DWORD PTR [rdi],esi
    0x2338c72: mov    rax,QWORD PTR [rdx]
    0x2338c75: mov    QWORD PTR [rdi+0x8],rax
    0x2338c79: mov    rax,QWORD PTR [rdx+0x8]
    0x2338c7d: mov    QWORD PTR [rdi+0x10],rax
    0x2338c81: test   rax,rax
    0x2338c84: je     2338c8f
    0x2338c86: lock add QWORD PTR [rax+0x8],0x1
    0x2338c8f: ret
    */
    xp2::unimplemented(0x2338c70);
}

} // namespace xp2::GameEffects
