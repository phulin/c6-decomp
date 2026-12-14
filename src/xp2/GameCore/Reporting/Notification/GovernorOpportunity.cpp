#include "xp2/GameCore/Reporting/Notification/GovernorOpportunity.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2d200
GovernorOpportunity::GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d200: push   rbx
    0x2d2d201: mov    rbx,rdi
    0x2d2d204: mov    esi,0x66b458a0
    0x2d2d209: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2d20e: mov    rax,QWORD PTR [rip+0xdd8c2b]        # 3b05e40 <vtable for GameCore::Reporting::Notification::GovernorOpportunity+0xfdb0>
    0x2d2d215: add    rax,0x10
    0x2d2d219: mov    QWORD PTR [rbx],rax
    0x2d2d21c: pop    rbx
    0x2d2d21d: ret
    */
    xp2::unimplemented(0x2d2d200);
}

// XP2 pending 0x2d2d2c0
GameCore::Reporting::Notification::Instance * GovernorOpportunity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2d2c0: mov    eax,edx
    0x2d2d2c2: mov    ecx,esi
    0x2d2d2c4: mov    edx,edi
    0x2d2d2c6: lea    rdi,[rip+0x53]        # 2d2d320 <GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2d2cd: lea    rsi,[rip+0xeda48c]        # 3c07760 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2d2d4: xor    r9d,r9d
    0x2d2d2d7: mov    r8d,eax
    0x2d2d2da: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2d2c0);
}

// XP2 pending 0x2d2d2e0
void GovernorOpportunity::Register() {
    /* XP2 assembly
    0x2d2d2e0: push   rax
    0x2d2d2e1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2d2e6: mov    rcx,QWORD PTR [rax]
    0x2d2d2e9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2d2f0: mov    rdx,QWORD PTR [rip+0xdf2af9]        # 3b1fdf0 <GameCore::Reporting::Notification::GovernorOpportunity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf2b30>
    0x2d2d2f7: mov    esi,0x66b458a0
    0x2d2d2fc: mov    rdi,rax
    0x2d2d2ff: pop    rax
    0x2d2d300: jmp    rcx
    */
    xp2::unimplemented(0x2d2d2e0);
}

// XP2 pending 0x2d2d3a0
GovernorOpportunity::~GovernorOpportunity() {
    /* XP2 assembly
    0x2d2d3a0: push   rbx
    0x2d2d3a1: mov    rbx,rdi
    0x2d2d3a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d3a9: mov    rdi,rbx
    0x2d2d3ac: pop    rbx
    0x2d2d3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d3a0);
}

} // namespace xp2::GameCore::Reporting::Notification
