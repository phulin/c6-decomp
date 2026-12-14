#include "xp2/GameCore/Pathfinder/Instance.hpp"

namespace xp2::GameCore::Pathfinder {

// XP2 pending 0x2a50500
// XP2 pending 0x2a50570
Instance::~Instance() {
    /* XP2 assembly
    0x2a50500: push   r14
    0x2a50502: push   rbx
    0x2a50503: push   rax
    0x2a50504: mov    rbx,rdi
    0x2a50507: mov    rax,QWORD PTR [rip+0x10bfbe2]        # 3b100f0 <vtable for GameCore::Pathfinder::Instance+0x3a750>
    0x2a5050e: add    rax,0x10
    0x2a50512: mov    QWORD PTR [rbx],rax
    0x2a50515: call   1f6f5d0 <GameCore::Pathfinder::Instance::Uninitialize()@plt>
    0x2a5051a: lea    rdi,[rbx+0x180]
    0x2a50521: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x2a50526: add    rbx,0x160
    0x2a5052d: mov    rdi,rbx
    0x2a50530: add    rsp,0x8
    0x2a50534: pop    rbx
    0x2a50535: pop    r14
    0x2a50537: jmp    1ea9880 <Types::Vector<GameCore::Pathfinder::WorkingNode*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a5053c: mov    r14,rax
    0x2a5053f: lea    rdi,[rbx+0x180]
    0x2a50546: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x2a5054b: add    rbx,0x160
    0x2a50552: mov    rdi,rbx
    0x2a50555: call   1ea9880 <Types::Vector<GameCore::Pathfinder::WorkingNode*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2a5055a: mov    rdi,r14
    0x2a5055d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2a50570: push   rbx
    0x2a50571: mov    rbx,rdi
    0x2a50574: call   1f1f200 <GameCore::Pathfinder::Instance::~Instance()@plt>
    0x2a50579: mov    rdi,rbx
    0x2a5057c: pop    rbx
    0x2a5057d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a50500);
}

} // namespace xp2::GameCore::Pathfinder
