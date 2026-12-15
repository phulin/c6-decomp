#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d317b0
void PromoteUnit::Construct() {
    /* XP2 assembly
    0x2d317b0: push   r14
    0x2d317b2: push   rbx
    0x2d317b3: push   rax
    0x2d317b4: mov    rbx,rdi
    0x2d317b7: mov    esi,0x2ba6e111
    0x2d317bc: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d317c1: mov    rax,QWORD PTR [rip+0xde4c68]        # 3b16430 <vtable for GameCore::Reporting::Notification::PromoteUnit+0x1fe40>
    0x2d317c8: add    rax,0x10
    0x2d317cc: mov    QWORD PTR [rbx],rax
    0x2d317cf: lea    rdi,[rbx+0x1a0]
    0x2d317d6: call   1f33080 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2d317db: add    rsp,0x8
    0x2d317df: pop    rbx
    0x2d317e0: pop    r14
    0x2d317e2: ret
    0x2d317e3: mov    r14,rax
    0x2d317e6: mov    rdi,rbx
    0x2d317e9: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d317ee: mov    rdi,r14
    0x2d317f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d317b0);
}

// XP2 pending 0x2d31df0
// XP2 pending 0x2d31e20
void PromoteUnit::Destruct() {
    /* XP2 assembly
    0x2d31df0: push   rbx
    0x2d31df1: mov    rbx,rdi
    0x2d31df4: mov    rax,QWORD PTR [rip+0xde4635]        # 3b16430 <vtable for GameCore::Reporting::Notification::PromoteUnit+0x1fe40>
    0x2d31dfb: add    rax,0x10
    0x2d31dff: mov    QWORD PTR [rbx],rax
    0x2d31e02: lea    rdi,[rbx+0x1a0]
    0x2d31e09: call   1f312c0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d31e0e: mov    rdi,rbx
    0x2d31e11: pop    rbx
    0x2d31e12: jmp    1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x2d31e20: push   rbx
    0x2d31e21: mov    rbx,rdi
    0x2d31e24: call   1eeae40 <GameCore::Reporting::Notification::PromoteUnit::~PromoteUnit()@plt>
    0x2d31e29: mov    rdi,rbx
    0x2d31e2c: pop    rbx
    0x2d31e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d31df0);
}

} // namespace GameCore::Reporting::Notification
