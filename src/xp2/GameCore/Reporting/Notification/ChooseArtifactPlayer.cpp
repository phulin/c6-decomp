#include "xp2/GameCore/Reporting/Notification/ChooseArtifactPlayer.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d293a0
ChooseArtifactPlayer::ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d293a0: push   rbx
    0x2d293a1: mov    rbx,rdi
    0x2d293a4: mov    esi,0x6819cf98
    0x2d293a9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d293ae: mov    rax,QWORD PTR [rip+0xde23ab]        # 3b0b760 <vtable for GameCore::Reporting::Notification::ChooseArtifactPlayer+0x16d90>
    0x2d293b5: add    rax,0x10
    0x2d293b9: mov    QWORD PTR [rbx],rax
    0x2d293bc: pop    rbx
    0x2d293bd: ret
    */
    xp2::unimplemented(0x2d293a0);
}

// XP2 pending 0x2d294e0
GameCore::Reporting::Notification::Instance * ChooseArtifactPlayer::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d294e0: mov    eax,edx
    0x2d294e2: mov    ecx,esi
    0x2d294e4: mov    edx,edi
    0x2d294e6: lea    rdi,[rip+0x53]        # 2d29540 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d294ed: lea    rsi,[rip+0xeddeec]        # 3c073e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d294f4: xor    r9d,r9d
    0x2d294f7: mov    r8d,eax
    0x2d294fa: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d294e0);
}

// XP2 pending 0x2d29500
void ChooseArtifactPlayer::Register() {
    /* XP2 assembly
    0x2d29500: push   rax
    0x2d29501: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29506: mov    rcx,QWORD PTR [rax]
    0x2d29509: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29510: mov    rdx,QWORD PTR [rip+0xded201]        # 3b16718 <GameCore::Reporting::Notification::ChooseArtifactPlayer::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xded238>
    0x2d29517: mov    esi,0x6819cf98
    0x2d2951c: mov    rdi,rax
    0x2d2951f: pop    rax
    0x2d29520: jmp    rcx
    */
    xp2::unimplemented(0x2d29500);
}

// XP2 pending 0x2d295c0
ChooseArtifactPlayer::~ChooseArtifactPlayer() {
    /* XP2 assembly
    0x2d295c0: push   rbx
    0x2d295c1: mov    rbx,rdi
    0x2d295c4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d295c9: mov    rdi,rbx
    0x2d295cc: pop    rbx
    0x2d295cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d295c0);
}

} // namespace xp2::GameCore::Reporting::Notification
