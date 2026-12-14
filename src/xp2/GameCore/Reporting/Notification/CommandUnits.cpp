#include "xp2/GameCore/Reporting/Notification/CommandUnits.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2aaf0
GameCore::Reporting::Notification::Instance * CommandUnits::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2aaf0: mov    eax,edx
    0x2d2aaf2: mov    ecx,esi
    0x2d2aaf4: mov    edx,edi
    0x2d2aaf6: lea    rdi,[rip+0x53]        # 2d2ab50 <GameCore::Reporting::Notification::CommandUnits::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2aafd: lea    rsi,[rip+0xedca5c]        # 3c07560 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ab04: xor    r9d,r9d
    0x2d2ab07: mov    r8d,eax
    0x2d2ab0a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2aaf0);
}

// XP2 pending 0x2d2ab10
void CommandUnits::Register() {
    /* XP2 assembly
    0x2d2ab10: push   rax
    0x2d2ab11: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ab16: mov    rcx,QWORD PTR [rax]
    0x2d2ab19: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ab20: mov    rdx,QWORD PTR [rip+0xdf01e1]        # 3b1ad08 <GameCore::Reporting::Notification::CommandUnits::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf0218>
    0x2d2ab27: mov    esi,0xfe4d413d
    0x2d2ab2c: mov    rdi,rax
    0x2d2ab2f: pop    rax
    0x2d2ab30: jmp    rcx
    */
    xp2::unimplemented(0x2d2ab10);
}

// XP2 pending 0x2d2abd0
CommandUnits::~CommandUnits() {
    /* XP2 assembly
    0x2d2abd0: push   rbx
    0x2d2abd1: mov    rbx,rdi
    0x2d2abd4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2abd9: mov    rdi,rbx
    0x2d2abdc: pop    rbx
    0x2d2abdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2abd0);
}

} // namespace xp2::GameCore::Reporting::Notification
