#include "xp2/GameCore/Reporting/Notification/ConsiderCongress.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2b0b0
ConsiderCongress::ConsiderCongress() {
    /* XP2 assembly
    0x2d2b0b0: push   rbx
    0x2d2b0b1: mov    rbx,rdi
    0x2d2b0b4: mov    esi,0x35600c64
    0x2d2b0b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b0be: mov    rax,QWORD PTR [rip+0xdee5eb]        # 3b196b0 <vtable for GameCore::Reporting::Notification::ConsiderCongress+0x23fe0>
    0x2d2b0c5: add    rax,0x10
    0x2d2b0c9: mov    QWORD PTR [rbx],rax
    0x2d2b0cc: pop    rbx
    0x2d2b0cd: ret
    */
    xp2::unimplemented(0x2d2b0b0);
}

// XP2 pending 0x2d2b1f0
GameCore::Reporting::Notification::Instance * ConsiderCongress::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2b1f0: mov    eax,edx
    0x2d2b1f2: mov    ecx,esi
    0x2d2b1f4: mov    edx,edi
    0x2d2b1f6: lea    rdi,[rip+0x53]        # 2d2b250 <GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b1fd: lea    rsi,[rip+0xedc3dc]        # 3c075e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b204: xor    r9d,r9d
    0x2d2b207: mov    r8d,eax
    0x2d2b20a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2b1f0);
}

// XP2 pending 0x2d2b210
void ConsiderCongress::Register() {
    /* XP2 assembly
    0x2d2b210: push   rax
    0x2d2b211: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b216: mov    rcx,QWORD PTR [rax]
    0x2d2b219: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b220: mov    rdx,QWORD PTR [rip+0xded929]        # 3b18b50 <GameCore::Reporting::Notification::ConsiderCongress::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded960>
    0x2d2b227: mov    esi,0x35600c64
    0x2d2b22c: mov    rdi,rax
    0x2d2b22f: pop    rax
    0x2d2b230: jmp    rcx
    */
    xp2::unimplemented(0x2d2b210);
}

// XP2 pending 0x2d2b2e0
ConsiderCongress::~ConsiderCongress() {
    /* XP2 assembly
    0x2d2b2e0: push   rbx
    0x2d2b2e1: mov    rbx,rdi
    0x2d2b2e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b2e9: mov    rdi,rbx
    0x2d2b2ec: pop    rbx
    0x2d2b2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b2e0);
}

} // namespace xp2::GameCore::Reporting::Notification
