#include "xp2/GameCore/Reporting/Notification/CommemorationAvailable.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2abf0
CommemorationAvailable::CommemorationAvailable() {
    /* XP2 assembly
    0x2d2abf0: push   rbx
    0x2d2abf1: mov    rbx,rdi
    0x2d2abf4: mov    esi,0x403ba153
    0x2d2abf9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2abfe: mov    rax,QWORD PTR [rip+0xdede23]        # 3b18a28 <vtable for GameCore::Reporting::Notification::CommemorationAvailable+0x235c8>
    0x2d2ac05: add    rax,0x10
    0x2d2ac09: mov    QWORD PTR [rbx],rax
    0x2d2ac0c: pop    rbx
    0x2d2ac0d: ret
    */
    xp2::unimplemented(0x2d2abf0);
}

// XP2 pending 0x2d2aca0
GameCore::Reporting::Notification::Instance * CommemorationAvailable::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2aca0: mov    eax,edx
    0x2d2aca2: mov    ecx,esi
    0x2d2aca4: mov    edx,edi
    0x2d2aca6: lea    rdi,[rip+0x53]        # 2d2ad00 <GameCore::Reporting::Notification::CommemorationAvailable::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2acad: lea    rsi,[rip+0xedc8cc]        # 3c07580 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2acb4: xor    r9d,r9d
    0x2d2acb7: mov    r8d,eax
    0x2d2acba: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2aca0);
}

// XP2 pending 0x2d2acc0
void CommemorationAvailable::Register() {
    /* XP2 assembly
    0x2d2acc0: push   rax
    0x2d2acc1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2acc6: mov    rcx,QWORD PTR [rax]
    0x2d2acc9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2acd0: mov    rdx,QWORD PTR [rip+0xde84e9]        # 3b131c0 <GameCore::Reporting::Notification::CommemorationAvailable::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde8520>
    0x2d2acd7: mov    esi,0x403ba153
    0x2d2acdc: mov    rdi,rax
    0x2d2acdf: pop    rax
    0x2d2ace0: jmp    rcx
    */
    xp2::unimplemented(0x2d2acc0);
}

// XP2 pending 0x2d2ad80
CommemorationAvailable::~CommemorationAvailable() {
    /* XP2 assembly
    0x2d2ad80: push   rbx
    0x2d2ad81: mov    rbx,rdi
    0x2d2ad84: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ad89: mov    rdi,rbx
    0x2d2ad8c: pop    rbx
    0x2d2ad8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2ad80);
}

} // namespace xp2::GameCore::Reporting::Notification
