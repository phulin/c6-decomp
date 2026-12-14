#include "xp2/GameCore/Reporting/Notification/ConsiderDisloyalCity.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2b300
ConsiderDisloyalCity::ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b300: push   rbx
    0x2d2b301: mov    rbx,rdi
    0x2d2b304: mov    esi,0x291bf084
    0x2d2b309: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b30e: mov    rax,QWORD PTR [rip+0xde4e9b]        # 3b101b0 <vtable for GameCore::Reporting::Notification::ConsiderDisloyalCity+0x1aa10>
    0x2d2b315: add    rax,0x10
    0x2d2b319: mov    QWORD PTR [rbx],rax
    0x2d2b31c: pop    rbx
    0x2d2b31d: ret
    */
    xp2::unimplemented(0x2d2b300);
}

// XP2 pending 0x2d2b420
GameCore::Reporting::Notification::Instance * ConsiderDisloyalCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2b420: mov    eax,edx
    0x2d2b422: mov    ecx,esi
    0x2d2b424: mov    edx,edi
    0x2d2b426: lea    rdi,[rip+0x53]        # 2d2b480 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b42d: lea    rsi,[rip+0xedc1cc]        # 3c07600 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b434: xor    r9d,r9d
    0x2d2b437: mov    r8d,eax
    0x2d2b43a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2b420);
}

// XP2 pending 0x2d2b440
void ConsiderDisloyalCity::Register() {
    /* XP2 assembly
    0x2d2b440: push   rax
    0x2d2b441: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b446: mov    rcx,QWORD PTR [rax]
    0x2d2b449: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b450: mov    rdx,QWORD PTR [rip+0xdf20d1]        # 3b1d528 <GameCore::Reporting::Notification::ConsiderDisloyalCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf2108>
    0x2d2b457: mov    esi,0x291bf084
    0x2d2b45c: mov    rdi,rax
    0x2d2b45f: pop    rax
    0x2d2b460: jmp    rcx
    */
    xp2::unimplemented(0x2d2b440);
}

// XP2 pending 0x2d2b500
ConsiderDisloyalCity::~ConsiderDisloyalCity() {
    /* XP2 assembly
    0x2d2b500: push   rbx
    0x2d2b501: mov    rbx,rdi
    0x2d2b504: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b509: mov    rdi,rbx
    0x2d2b50c: pop    rbx
    0x2d2b50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b500);
}

} // namespace xp2::GameCore::Reporting::Notification
