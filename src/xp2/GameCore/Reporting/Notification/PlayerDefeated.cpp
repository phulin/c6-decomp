#include "xp2/GameCore/Reporting/Notification/PlayerDefeated.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d313d0
PlayerDefeated::PlayerDefeated() {
    /* XP2 assembly
    0x2d313d0: push   rbx
    0x2d313d1: mov    rbx,rdi
    0x2d313d4: mov    esi,0x85ace716
    0x2d313d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d313de: mov    rax,QWORD PTR [rip+0xdd49f3]        # 3b05dd8 <vtable for GameCore::Reporting::Notification::PlayerDefeated+0xf988>
    0x2d313e5: add    rax,0x10
    0x2d313e9: mov    QWORD PTR [rbx],rax
    0x2d313ec: pop    rbx
    0x2d313ed: ret
    */
    xp2::unimplemented(0x2d313d0);
}

// XP2 pending 0x2d31520
GameCore::Reporting::Notification::Instance * PlayerDefeated::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d31520: mov    r9,rcx
    0x2d31523: mov    eax,edx
    0x2d31525: mov    ecx,esi
    0x2d31527: mov    edx,edi
    0x2d31529: lea    rdi,[rip+0x50]        # 2d31580 <GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d31530: lea    rsi,[rip+0xed6319]        # 3c07850 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d31537: mov    r8d,eax
    0x2d3153a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d31520);
}

// XP2 pending 0x2d31540
void PlayerDefeated::Register() {
    /* XP2 assembly
    0x2d31540: push   rax
    0x2d31541: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d31546: mov    rcx,QWORD PTR [rax]
    0x2d31549: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d31550: mov    rdx,QWORD PTR [rip+0xded071]        # 3b1e5c8 <GameCore::Reporting::Notification::PlayerDefeated::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded0a8>
    0x2d31557: mov    esi,0x85ace716
    0x2d3155c: mov    rdi,rax
    0x2d3155f: pop    rax
    0x2d31560: jmp    rcx
    */
    xp2::unimplemented(0x2d31540);
}

// XP2 pending 0x2d31600
PlayerDefeated::~PlayerDefeated() {
    /* XP2 assembly
    0x2d31600: push   rbx
    0x2d31601: mov    rbx,rdi
    0x2d31604: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d31609: mov    rdi,rbx
    0x2d3160c: pop    rbx
    0x2d3160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d31600);
}

} // namespace xp2::GameCore::Reporting::Notification
