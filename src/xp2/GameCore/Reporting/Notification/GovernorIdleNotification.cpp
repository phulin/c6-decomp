#include "xp2/GameCore/Reporting/Notification/GovernorIdleNotification.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2d050
GovernorIdleNotification::GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d050: push   rbx
    0x2d2d051: mov    rbx,rdi
    0x2d2d054: mov    esi,0x22508f03
    0x2d2d059: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d05e: mov    rax,QWORD PTR [rip+0xddf9a3]        # 3b0ca08 <vtable for GameCore::Reporting::Notification::GovernorIdleNotification+0x16a48>
    0x2d2d065: add    rax,0x10
    0x2d2d069: mov    QWORD PTR [rbx],rax
    0x2d2d06c: pop    rbx
    0x2d2d06d: ret
    */
    xp2::unimplemented(0x2d2d050);
}

// XP2 pending 0x2d2d100
GameCore::Reporting::Notification::Instance * GovernorIdleNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2d100: mov    eax,edx
    0x2d2d102: mov    ecx,esi
    0x2d2d104: mov    edx,edi
    0x2d2d106: lea    rdi,[rip+0x53]        # 2d2d160 <GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d10d: lea    rsi,[rip+0xeda62c]        # 3c07740 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d114: xor    r9d,r9d
    0x2d2d117: mov    r8d,eax
    0x2d2d11a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2d100);
}

// XP2 pending 0x2d2d120
void GovernorIdleNotification::Register() {
    /* XP2 assembly
    0x2d2d120: push   rax
    0x2d2d121: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d126: mov    rcx,QWORD PTR [rax]
    0x2d2d129: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d130: mov    rdx,QWORD PTR [rip+0xde76a9]        # 3b147e0 <GameCore::Reporting::Notification::GovernorIdleNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde76e0>
    0x2d2d137: mov    esi,0x22508f03
    0x2d2d13c: mov    rdi,rax
    0x2d2d13f: pop    rax
    0x2d2d140: jmp    rcx
    */
    xp2::unimplemented(0x2d2d120);
}

// XP2 pending 0x2d2d1e0
GovernorIdleNotification::~GovernorIdleNotification() {
    /* XP2 assembly
    0x2d2d1e0: push   rbx
    0x2d2d1e1: mov    rbx,rdi
    0x2d2d1e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d1e9: mov    rdi,rbx
    0x2d2d1ec: pop    rbx
    0x2d2d1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d1e0);
}

} // namespace xp2::GameCore::Reporting::Notification
