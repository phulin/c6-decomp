#include "xp2/GameCore/Reporting/Notification/ClaimGreatPerson.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2a810
ClaimGreatPerson::ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a810: push   rbx
    0x2d2a811: mov    rbx,rdi
    0x2d2a814: mov    esi,0xeb9cfe56
    0x2d2a819: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a81e: mov    rax,QWORD PTR [rip+0xde66a3]        # 3b10ec8 <vtable for GameCore::Reporting::Notification::ClaimGreatPerson+0x1bc08>
    0x2d2a825: add    rax,0x10
    0x2d2a829: mov    QWORD PTR [rbx],rax
    0x2d2a82c: pop    rbx
    0x2d2a82d: ret
    */
    xp2::unimplemented(0x2d2a810);
}

// XP2 pending 0x2d2a8c0
GameCore::Reporting::Notification::Instance * ClaimGreatPerson::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2a8c0: mov    eax,edx
    0x2d2a8c2: mov    ecx,esi
    0x2d2a8c4: mov    edx,edi
    0x2d2a8c6: lea    rdi,[rip+0x53]        # 2d2a920 <GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a8cd: lea    rsi,[rip+0xedcc6c]        # 3c07540 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a8d4: xor    r9d,r9d
    0x2d2a8d7: mov    r8d,eax
    0x2d2a8da: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2a8c0);
}

// XP2 pending 0x2d2a8e0
void ClaimGreatPerson::Register() {
    /* XP2 assembly
    0x2d2a8e0: push   rax
    0x2d2a8e1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a8e6: mov    rcx,QWORD PTR [rax]
    0x2d2a8e9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a8f0: mov    rdx,QWORD PTR [rip+0xdef7b1]        # 3b1a0a8 <GameCore::Reporting::Notification::ClaimGreatPerson::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdef7e8>
    0x2d2a8f7: mov    esi,0xeb9cfe56
    0x2d2a8fc: mov    rdi,rax
    0x2d2a8ff: pop    rax
    0x2d2a900: jmp    rcx
    */
    xp2::unimplemented(0x2d2a8e0);
}

// XP2 pending 0x2d2a9a0
ClaimGreatPerson::~ClaimGreatPerson() {
    /* XP2 assembly
    0x2d2a9a0: push   rbx
    0x2d2a9a1: mov    rbx,rdi
    0x2d2a9a4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a9a9: mov    rdi,rbx
    0x2d2a9ac: pop    rbx
    0x2d2a9ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2a9a0);
}

} // namespace xp2::GameCore::Reporting::Notification
