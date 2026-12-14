#include "xp2/GameCore/Reporting/Notification/GovernorPromotionNotification.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2d3c0
GovernorPromotionNotification::GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d3c0: push   rbx
    0x2d2d3c1: mov    rbx,rdi
    0x2d2d3c4: mov    esi,0xe713cfb6
    0x2d2d3c9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d3ce: mov    rax,QWORD PTR [rip+0xdee2a3]        # 3b1b678 <vtable for GameCore::Reporting::Notification::GovernorPromotionNotification+0x25518>
    0x2d2d3d5: add    rax,0x10
    0x2d2d3d9: mov    QWORD PTR [rbx],rax
    0x2d2d3dc: pop    rbx
    0x2d2d3dd: ret
    */
    xp2::unimplemented(0x2d2d3c0);
}

// XP2 pending 0x2d2d480
GameCore::Reporting::Notification::Instance * GovernorPromotionNotification::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2d480: mov    eax,edx
    0x2d2d482: mov    ecx,esi
    0x2d2d484: mov    edx,edi
    0x2d2d486: lea    rdi,[rip+0x53]        # 2d2d4e0 <GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d48d: lea    rsi,[rip+0xeda2ec]        # 3c07780 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d494: xor    r9d,r9d
    0x2d2d497: mov    r8d,eax
    0x2d2d49a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2d480);
}

// XP2 pending 0x2d2d4a0
void GovernorPromotionNotification::Register() {
    /* XP2 assembly
    0x2d2d4a0: push   rax
    0x2d2d4a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d4a6: mov    rcx,QWORD PTR [rax]
    0x2d2d4a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d4b0: mov    rdx,QWORD PTR [rip+0xde3151]        # 3b10608 <GameCore::Reporting::Notification::GovernorPromotionNotification::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde3188>
    0x2d2d4b7: mov    esi,0xe713cfb6
    0x2d2d4bc: mov    rdi,rax
    0x2d2d4bf: pop    rax
    0x2d2d4c0: jmp    rcx
    */
    xp2::unimplemented(0x2d2d4a0);
}

// XP2 pending 0x2d2d560
GovernorPromotionNotification::~GovernorPromotionNotification() {
    /* XP2 assembly
    0x2d2d560: push   rbx
    0x2d2d561: mov    rbx,rdi
    0x2d2d564: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d569: mov    rdi,rbx
    0x2d2d56c: pop    rbx
    0x2d2d56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d560);
}

} // namespace xp2::GameCore::Reporting::Notification
