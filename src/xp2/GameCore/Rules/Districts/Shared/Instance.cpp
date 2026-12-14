#include "xp2/GameCore/Rules/Districts/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Districts::Shared {

// XP2 pending 0x26ad550
Instance::Instance() {
    /* XP2 assembly
    0x26ad550: ret
    */
    xp2::unimplemented(0x26ad550);
}

// XP2 pending 0x26ad670
bool Instance::DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch) {
    /* XP2 assembly
    0x26ad670: push   rbp
    0x26ad671: push   r15
    0x26ad673: push   r14
    0x26ad675: push   r12
    0x26ad677: push   rbx
    0x26ad678: mov    r14d,ecx
    0x26ad67b: mov    rbp,rdx
    0x26ad67e: mov    r15,rdi
    0x26ad681: cmp    rsi,rbp
    0x26ad684: je     26ad6c9
    0x26ad686: mov    r12d,0xffffffff
    0x26ad68c: mov    ebx,0xffffffff
    0x26ad691: test   rsi,rsi
    0x26ad694: je     26ad6a0
    0x26ad696: mov    rdi,rsi
    0x26ad699: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x26ad69e: mov    ebx,eax
    0x26ad6a0: test   rbp,rbp
    0x26ad6a3: je     26ad6b0
    0x26ad6a5: mov    rdi,rbp
    0x26ad6a8: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x26ad6ad: mov    r12d,eax
    0x26ad6b0: movzx  ecx,r14b
    0x26ad6b4: mov    rdi,r15
    0x26ad6b7: mov    esi,ebx
    0x26ad6b9: mov    edx,r12d
    0x26ad6bc: pop    rbx
    0x26ad6bd: pop    r12
    0x26ad6bf: pop    r14
    0x26ad6c1: pop    r15
    0x26ad6c3: pop    rbp
    0x26ad6c4: jmp    1e11f60 <GameCore::Rules::Districts::Shared::Instance::DistrictsMatch(GameCore::DistrictTypes, GameCore::DistrictTypes, bool)@plt>
    0x26ad6c9: mov    al,0x1
    0x26ad6cb: pop    rbx
    0x26ad6cc: pop    r12
    0x26ad6ce: pop    r14
    0x26ad6d0: pop    r15
    0x26ad6d2: pop    rbp
    0x26ad6d3: ret
    */
    xp2::unimplemented(0x26ad670);
}

} // namespace xp2::GameCore::Rules::Districts::Shared
