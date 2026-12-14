#include "xp2/GameCore/Reporting/Notification/ChooseDragnetPriority.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d29bf0
ChooseDragnetPriority::ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29bf0: push   rbx
    0x2d29bf1: mov    rbx,rdi
    0x2d29bf4: mov    esi,0x652183a2
    0x2d29bf9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29bfe: mov    rax,QWORD PTR [rip+0xde3923]        # 3b0d528 <vtable for GameCore::Reporting::Notification::ChooseDragnetPriority+0x18818>
    0x2d29c05: add    rax,0x10
    0x2d29c09: mov    QWORD PTR [rbx],rax
    0x2d29c0c: pop    rbx
    0x2d29c0d: ret
    */
    xp2::unimplemented(0x2d29bf0);
}

// XP2 pending 0x2d29c80
GameCore::Reporting::Notification::Instance * ChooseDragnetPriority::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d29c80: mov    eax,edx
    0x2d29c82: mov    ecx,esi
    0x2d29c84: mov    edx,edi
    0x2d29c86: lea    rdi,[rip+0x53]        # 2d29ce0 <GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29c8d: lea    rsi,[rip+0xedd7cc]        # 3c07460 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29c94: xor    r9d,r9d
    0x2d29c97: mov    r8d,eax
    0x2d29c9a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d29c80);
}

// XP2 pending 0x2d29ca0
void ChooseDragnetPriority::Register() {
    /* XP2 assembly
    0x2d29ca0: push   rax
    0x2d29ca1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29ca6: mov    rcx,QWORD PTR [rax]
    0x2d29ca9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29cb0: mov    rdx,QWORD PTR [rip+0xdf3231]        # 3b1cee8 <GameCore::Reporting::Notification::ChooseDragnetPriority::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf3268>
    0x2d29cb7: mov    esi,0x652183a2
    0x2d29cbc: mov    rdi,rax
    0x2d29cbf: pop    rax
    0x2d29cc0: jmp    rcx
    */
    xp2::unimplemented(0x2d29ca0);
}

// XP2 pending 0x2d29d60
ChooseDragnetPriority::~ChooseDragnetPriority() {
    /* XP2 assembly
    0x2d29d60: push   rbx
    0x2d29d61: mov    rbx,rdi
    0x2d29d64: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29d69: mov    rdi,rbx
    0x2d29d6c: pop    rbx
    0x2d29d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29d60);
}

} // namespace xp2::GameCore::Reporting::Notification
