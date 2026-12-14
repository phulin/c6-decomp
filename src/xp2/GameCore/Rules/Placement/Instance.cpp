#include "xp2/GameCore/Rules/Placement/Instance.hpp"

namespace xp2::GameCore::Rules::Placement {

// XP2 pending 0x2bef0f0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bef0f0: mov    al,0x1
    0x2bef0f2: cmp    esi,0xf3e6941e
    0x2bef0f8: je     2bef0fe
    0x2bef0fa: test   esi,esi
    0x2bef0fc: jne    2bef0ff
    0x2bef0fe: ret
    0x2bef0ff: xor    eax,eax
    0x2bef101: ret
    */
    xp2::unimplemented(0x2bef0f0);
}

// XP2 pending 0x2bef110
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bef110: cmp    esi,0xf3e6941e
    0x2bef116: sete   al
    0x2bef119: ret
    */
    xp2::unimplemented(0x2bef110);
}

// XP2 pending 0x2bef120
Instance::Instance() {
    /* XP2 assembly
    0x2bef120: push   rbx
    0x2bef121: mov    rbx,rdi
    0x2bef124: call   1f51080 <GameCore::Rules::Placement::Shared::Instance::Instance()@plt>
    0x2bef129: mov    rdi,rbx
    0x2bef12c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bef131: mov    rax,QWORD PTR [rip+0xf2b858]        # 3b1a990 <vtable for GameCore::Rules::Placement::Instance+0x36f50>
    0x2bef138: add    rax,0x10
    0x2bef13c: mov    QWORD PTR [rbx],rax
    0x2bef13f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bef146: pop    rbx
    0x2bef147: ret
    */
    xp2::unimplemented(0x2bef120);
}

// XP2 pending 0x2bef330
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bef330: mov    rdi,QWORD PTR [rip+0x1017479]        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef337: test   rdi,rdi
    0x2bef33a: je     2bef347
    0x2bef33c: push   rax
    0x2bef33d: mov    rax,QWORD PTR [rdi]
    0x2bef340: call   QWORD PTR [rax+0x8]
    0x2bef343: add    rsp,0x8
    0x2bef347: mov    QWORD PTR [rip+0x101745e],0x0        # 3c067b0 <GameCore::Rules::Placement::ms_pkInstance>
    0x2bef352: ret
    */
    xp2::unimplemented(0x2bef330);
}

// XP2 pending 0x2bf10a0
Instance::~Instance() {
    /* XP2 assembly
    0x2bf10a0: push   rbx
    0x2bf10a1: mov    rbx,rdi
    0x2bf10a4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf10a9: mov    rdi,rbx
    0x2bf10ac: pop    rbx
    0x2bf10ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bf10a0);
}

} // namespace xp2::GameCore::Rules::Placement
