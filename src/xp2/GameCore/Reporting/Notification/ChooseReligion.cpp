#include "xp2/GameCore/Reporting/Notification/ChooseReligion.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2a0d0
ChooseReligion::ChooseReligion() {
    /* XP2 assembly
    0x2d2a0d0: push   rbx
    0x2d2a0d1: mov    rbx,rdi
    0x2d2a0d4: mov    esi,0xa6fdd52e
    0x2d2a0d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a0de: mov    rax,QWORD PTR [rip+0xde5a1b]        # 3b0fb00 <vtable for GameCore::Reporting::Notification::ChooseReligion+0x1ab80>
    0x2d2a0e5: add    rax,0x10
    0x2d2a0e9: mov    QWORD PTR [rbx],rax
    0x2d2a0ec: pop    rbx
    0x2d2a0ed: ret
    */
    xp2::unimplemented(0x2d2a0d0);
}

// XP2 pending 0x2d2a1d0
GameCore::Reporting::Notification::Instance * ChooseReligion::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2a1d0: mov    eax,edx
    0x2d2a1d2: mov    ecx,esi
    0x2d2a1d4: mov    edx,edi
    0x2d2a1d6: lea    rdi,[rip+0x53]        # 2d2a230 <GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a1dd: lea    rsi,[rip+0xedd2dc]        # 3c074c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a1e4: xor    r9d,r9d
    0x2d2a1e7: mov    r8d,eax
    0x2d2a1ea: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2a1d0);
}

// XP2 pending 0x2d2a1f0
void ChooseReligion::Register() {
    /* XP2 assembly
    0x2d2a1f0: push   rax
    0x2d2a1f1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a1f6: mov    rcx,QWORD PTR [rax]
    0x2d2a1f9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a200: mov    rdx,QWORD PTR [rip+0xde7c49]        # 3b11e50 <GameCore::Reporting::Notification::ChooseReligion::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde7c80>
    0x2d2a207: mov    esi,0xa6fdd52e
    0x2d2a20c: mov    rdi,rax
    0x2d2a20f: pop    rax
    0x2d2a210: jmp    rcx
    */
    xp2::unimplemented(0x2d2a1f0);
}

// XP2 pending 0x2d2a2b0
ChooseReligion::~ChooseReligion() {
    /* XP2 assembly
    0x2d2a2b0: push   rbx
    0x2d2a2b1: mov    rbx,rdi
    0x2d2a2b4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a2b9: mov    rdi,rbx
    0x2d2a2bc: pop    rbx
    0x2d2a2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a2b0);
}

} // namespace xp2::GameCore::Reporting::Notification
