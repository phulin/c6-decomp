#include "xp2/GameCore/Reporting/Notification/CongressInSession.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2ada0
CongressInSession::CongressInSession() {
    /* XP2 assembly
    0x2d2ada0: push   rbx
    0x2d2ada1: mov    rbx,rdi
    0x2d2ada4: mov    esi,0x3b627e38
    0x2d2ada9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2adae: mov    rax,QWORD PTR [rip+0xdf12b3]        # 3b1c068 <vtable for GameCore::Reporting::Notification::CongressInSession+0x26b38>
    0x2d2adb5: add    rax,0x10
    0x2d2adb9: mov    QWORD PTR [rbx],rax
    0x2d2adbc: pop    rbx
    0x2d2adbd: ret
    */
    xp2::unimplemented(0x2d2ada0);
}

// XP2 pending 0x2d2adc0
GameCore::Reporting::Notification::Instance * CongressInSession::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2adc0: mov    r9,rcx
    0x2d2adc3: mov    eax,edx
    0x2d2adc5: mov    ecx,esi
    0x2d2adc7: mov    edx,edi
    0x2d2adc9: lea    rdi,[rip+0xd0]        # 2d2aea0 <GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2add0: lea    rsi,[rip+0xedc7c9]        # 3c075a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2add7: mov    r8d,eax
    0x2d2adda: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2adc0);
}

// XP2 pending 0x2d2ade0
void CongressInSession::Register() {
    /* XP2 assembly
    0x2d2ade0: push   rax
    0x2d2ade1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ade6: mov    rcx,QWORD PTR [rax]
    0x2d2ade9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2adf0: mov    rdx,QWORD PTR [rip+0xdec869]        # 3b17660 <GameCore::Reporting::Notification::CongressInSession::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdec8a0>
    0x2d2adf7: mov    esi,0x3b627e38
    0x2d2adfc: mov    rdi,rax
    0x2d2adff: pop    rax
    0x2d2ae00: jmp    rcx
    */
    xp2::unimplemented(0x2d2ade0);
}

// XP2 pending 0x2d2af30
CongressInSession::~CongressInSession() {
    /* XP2 assembly
    0x2d2af30: push   rbx
    0x2d2af31: mov    rbx,rdi
    0x2d2af34: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2af39: mov    rdi,rbx
    0x2d2af3c: pop    rbx
    0x2d2af3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2af30);
}

} // namespace xp2::GameCore::Reporting::Notification
