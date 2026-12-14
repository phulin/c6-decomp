#include "xp2/GameCore/Game/VictoryManager.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a34a20
VictoryManager::DefeatRequirement::DefeatRequirement() {
    /* XP2 assembly
    0x2a34a20: push   r14
    0x2a34a22: push   rbx
    0x2a34a23: push   rax
    0x2a34a24: xorps  xmm0,xmm0
    0x2a34a27: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a34a2b: lea    rbx,[rdi+0x8]
    0x2a34a2f: add    rdi,0x18
    0x2a34a33: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2a34a38: add    rsp,0x8
    0x2a34a3c: pop    rbx
    0x2a34a3d: pop    r14
    0x2a34a3f: ret
    0x2a34a40: mov    r14,rax
    0x2a34a43: mov    rdi,rbx
    0x2a34a46: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a34a4b: mov    rdi,r14
    0x2a34a4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a34a20);
}

// XP2 pending 0x2a34a60
VictoryManager::DefeatRequirement::~DefeatRequirement() {
    /* XP2 assembly
    0x2a34a60: push   rbx
    0x2a34a61: mov    rbx,rdi
    0x2a34a64: lea    rdi,[rbx+0x18]
    0x2a34a68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a34a6d: add    rbx,0x8
    0x2a34a71: mov    rdi,rbx
    0x2a34a74: pop    rbx
    0x2a34a75: jmp    1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x2a34a60);
}

// XP2 pending 0x2a358d0
VictoryManager::DefeatRequirement & VictoryManager::DefeatRequirement::operator=(VictoryManager::DefeatRequirement &&) {
    /* XP2 assembly
    0x2a358d0: push   r14
    0x2a358d2: push   rbx
    0x2a358d3: sub    rsp,0x18
    0x2a358d7: mov    rbx,rsi
    0x2a358da: mov    r14,rdi
    0x2a358dd: mov    rax,QWORD PTR [rbx]
    0x2a358e0: mov    QWORD PTR [r14],rax
    0x2a358e3: mov    rax,QWORD PTR [rbx+0x8]
    0x2a358e7: mov    rcx,QWORD PTR [rbx+0x10]
    0x2a358eb: xorps  xmm0,xmm0
    0x2a358ee: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2a358f2: mov    rdx,QWORD PTR [r14+0x8]
    0x2a358f6: mov    QWORD PTR [rsp+0x8],rdx
    0x2a358fb: mov    QWORD PTR [r14+0x8],rax
    0x2a358ff: mov    rax,QWORD PTR [r14+0x10]
    0x2a35903: mov    QWORD PTR [rsp+0x10],rax
    0x2a35908: mov    QWORD PTR [r14+0x10],rcx
    0x2a3590c: lea    rdi,[rsp+0x8]
    0x2a35911: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a35916: lea    rdi,[r14+0x18]
    0x2a3591a: add    rbx,0x18
    0x2a3591e: mov    rsi,rbx
    0x2a35921: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2a35926: mov    rax,r14
    0x2a35929: add    rsp,0x18
    0x2a3592d: pop    rbx
    0x2a3592e: pop    r14
    0x2a35930: ret
    */
    xp2::unimplemented(0x2a358d0);
}

// XP2 pending 0x2a34a90
VictoryManager::VictoryRequirement::VictoryRequirement() {
    /* XP2 assembly
    0x2a34a90: push   r14
    0x2a34a92: push   rbx
    0x2a34a93: push   rax
    0x2a34a94: xorps  xmm0,xmm0
    0x2a34a97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2a34a9b: lea    rbx,[rdi+0x10]
    0x2a34a9f: add    rdi,0x20
    0x2a34aa3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2a34aa8: add    rsp,0x8
    0x2a34aac: pop    rbx
    0x2a34aad: pop    r14
    0x2a34aaf: ret
    0x2a34ab0: mov    r14,rax
    0x2a34ab3: mov    rdi,rbx
    0x2a34ab6: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a34abb: mov    rdi,r14
    0x2a34abe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a34a90);
}

// XP2 pending 0x2a34ae0
VictoryManager::VictoryRequirement::~VictoryRequirement() {
    /* XP2 assembly
    0x2a34ae0: push   rbx
    0x2a34ae1: mov    rbx,rdi
    0x2a34ae4: lea    rdi,[rbx+0x20]
    0x2a34ae8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a34aed: add    rbx,0x10
    0x2a34af1: mov    rdi,rbx
    0x2a34af4: pop    rbx
    0x2a34af5: jmp    1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x2a34ae0);
}

// XP2 pending 0x2a35940
VictoryManager::VictoryRequirement & VictoryManager::VictoryRequirement::operator=(VictoryManager::VictoryRequirement &&) {
    /* XP2 assembly
    0x2a35940: push   r14
    0x2a35942: push   rbx
    0x2a35943: sub    rsp,0x18
    0x2a35947: mov    rbx,rsi
    0x2a3594a: mov    r14,rdi
    0x2a3594d: mov    al,BYTE PTR [rbx+0x8]
    0x2a35950: mov    BYTE PTR [r14+0x8],al
    0x2a35954: mov    rax,QWORD PTR [rbx]
    0x2a35957: mov    QWORD PTR [r14],rax
    0x2a3595a: mov    rax,QWORD PTR [rbx+0x10]
    0x2a3595e: mov    rcx,QWORD PTR [rbx+0x18]
    0x2a35962: xorps  xmm0,xmm0
    0x2a35965: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2a35969: mov    rdx,QWORD PTR [r14+0x10]
    0x2a3596d: mov    QWORD PTR [rsp+0x8],rdx
    0x2a35972: mov    QWORD PTR [r14+0x10],rax
    0x2a35976: mov    rax,QWORD PTR [r14+0x18]
    0x2a3597a: mov    QWORD PTR [rsp+0x10],rax
    0x2a3597f: mov    QWORD PTR [r14+0x18],rcx
    0x2a35983: lea    rdi,[rsp+0x8]
    0x2a35988: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a3598d: lea    rdi,[r14+0x20]
    0x2a35991: add    rbx,0x20
    0x2a35995: mov    rsi,rbx
    0x2a35998: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2a3599d: mov    rax,r14
    0x2a359a0: add    rsp,0x18
    0x2a359a4: pop    rbx
    0x2a359a5: pop    r14
    0x2a359a7: ret
    */
    xp2::unimplemented(0x2a35940);
}

} // namespace xp2::GameCore::Game
