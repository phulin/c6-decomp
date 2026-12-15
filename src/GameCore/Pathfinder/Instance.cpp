#include "GameCore/Pathfinder/Instance.hpp"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a50500
// Linux XP2 RVA 0x2a50570
Instance::~Instance() {
    UninitializeInstance();
}

// XP2 pending 0x2a53e80
// XP2 pending 0x2a53ec0
void TwoLayer::Destruct() {
    /* XP2 assembly
    0x2a53e80: push   r14
    0x2a53e82: push   rbx
    0x2a53e83: push   rax
    0x2a53e84: mov    rbx,rdi
    0x2a53e87: mov    rax,QWORD PTR [rip+0x10b9b6a]        # 3b0d9f8 <vtable for GameCore::Pathfinder::TwoLayer+0x38018>
    0x2a53e8e: add    rax,0x10
    0x2a53e92: mov    QWORD PTR [rbx],rax
    0x2a53e95: call   1f27010 <GameCore::Pathfinder::TwoLayer::Uninitialize()@plt>
    0x2a53e9a: mov    rdi,rbx
    0x2a53e9d: add    rsp,0x8
    0x2a53ea1: pop    rbx
    0x2a53ea2: pop    r14
    0x2a53ea4: jmp    1f1f200 <GameCore::Pathfinder::Instance::~Instance()@plt>
    0x2a53ea9: mov    r14,rax
    0x2a53eac: mov    rdi,rbx
    0x2a53eaf: call   1f1f200 <GameCore::Pathfinder::Instance::~Instance()@plt>
    0x2a53eb4: mov    rdi,r14
    0x2a53eb7: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2a53ec0: push   rbx
    0x2a53ec1: mov    rbx,rdi
    0x2a53ec4: call   1ead6e0 <GameCore::Pathfinder::TwoLayer::~TwoLayer()@plt>
    0x2a53ec9: mov    rdi,rbx
    0x2a53ecc: pop    rbx
    0x2a53ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a53e80);
}

} // namespace GameCore::Pathfinder
