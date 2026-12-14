#include "xp2/GameEffects/Requirements/PlayerAlwaysAllowedCommemorationQuest.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b7170
const char * PlayerAlwaysAllowedCommemorationQuest::GetTypeName() {
    /* XP2 assembly
    0x23b7170: lea    rax,[rip+0xae8cde]        # 2e9fe55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa725>
    0x23b7177: ret
    */
    xp2::unimplemented(0x23b7170);
}

// XP2 pending 0x23b7180
void PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7180: ret
    */
    xp2::unimplemented(0x23b7180);
}

// XP2 pending 0x23b7240
// XP2 pending 0x23b72a0
PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    /* XP2 assembly
    0x23b7240: push   r15
    0x23b7242: push   r14
    0x23b7244: push   rbx
    0x23b7245: mov    rbx,rdi
    0x23b7248: mov    rax,QWORD PTR [rip+0x1762731]        # 3b19980 <vtable for GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest+0xe6ec0>
    0x23b724f: add    rax,0x10
    0x23b7253: mov    QWORD PTR [rbx],rax
    0x23b7256: lea    r14,[rbx+0x88]
    0x23b725d: mov    rdi,r14
    0x23b7260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b7265: mov    rdi,r14
    0x23b7268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b726d: mov    rdi,rbx
    0x23b7270: pop    rbx
    0x23b7271: pop    r14
    0x23b7273: pop    r15
    0x23b7275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b727a: mov    r15,rax
    0x23b727d: mov    rdi,r14
    0x23b7280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b7285: mov    rdi,rbx
    0x23b7288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b728d: mov    rdi,r15
    0x23b7290: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b72a0: push   rbx
    0x23b72a1: mov    rbx,rdi
    0x23b72a4: call   1e62760 <GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest()@plt>
    0x23b72a9: mov    rdi,rbx
    0x23b72ac: pop    rbx
    0x23b72ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b7240);
}

} // namespace xp2::GameEffects::Requirements
