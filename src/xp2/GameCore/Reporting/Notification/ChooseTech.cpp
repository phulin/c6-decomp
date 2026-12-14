#include "xp2/GameCore/Reporting/Notification/ChooseTech.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2a3b0
GameCore::Reporting::Notification::Instance * ChooseTech::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2a3b0: mov    eax,edx
    0x2d2a3b2: mov    ecx,esi
    0x2d2a3b4: mov    edx,edi
    0x2d2a3b6: lea    rdi,[rip+0x53]        # 2d2a410 <GameCore::Reporting::Notification::ChooseTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a3bd: lea    rsi,[rip+0xedd11c]        # 3c074e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a3c4: xor    r9d,r9d
    0x2d2a3c7: mov    r8d,eax
    0x2d2a3ca: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2a3b0);
}

// XP2 pending 0x2d2a3d0
void ChooseTech::Register() {
    /* XP2 assembly
    0x2d2a3d0: push   rax
    0x2d2a3d1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a3d6: mov    rcx,QWORD PTR [rax]
    0x2d2a3d9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a3e0: mov    rdx,QWORD PTR [rip+0xded4d1]        # 3b178b8 <GameCore::Reporting::Notification::ChooseTech::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded508>
    0x2d2a3e7: mov    esi,0x592df4c8
    0x2d2a3ec: mov    rdi,rax
    0x2d2a3ef: pop    rax
    0x2d2a3f0: jmp    rcx
    */
    xp2::unimplemented(0x2d2a3d0);
}

// XP2 pending 0x2d2a490
ChooseTech::~ChooseTech() {
    /* XP2 assembly
    0x2d2a490: push   rbx
    0x2d2a491: mov    rbx,rdi
    0x2d2a494: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a499: mov    rdi,rbx
    0x2d2a49c: pop    rbx
    0x2d2a49d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a490);
}

} // namespace xp2::GameCore::Reporting::Notification
