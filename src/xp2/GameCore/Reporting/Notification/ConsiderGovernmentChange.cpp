#include "xp2/GameCore/Reporting/Notification/ConsiderGovernmentChange.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2b520
ConsiderGovernmentChange::ConsiderGovernmentChange() {
    /* XP2 assembly
    0x2d2b520: push   rbx
    0x2d2b521: mov    rbx,rdi
    0x2d2b524: mov    esi,0xb6bfb191
    0x2d2b529: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b52e: mov    rax,QWORD PTR [rip+0xddd043]        # 3b08578 <vtable for GameCore::Reporting::Notification::ConsiderGovernmentChange+0x12d08>
    0x2d2b535: add    rax,0x10
    0x2d2b539: mov    QWORD PTR [rbx],rax
    0x2d2b53c: pop    rbx
    0x2d2b53d: ret
    */
    xp2::unimplemented(0x2d2b520);
}

// XP2 pending 0x2d2b610
GameCore::Reporting::Notification::Instance * ConsiderGovernmentChange::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2b610: mov    eax,edx
    0x2d2b612: mov    ecx,esi
    0x2d2b614: mov    edx,edi
    0x2d2b616: lea    rdi,[rip+0x53]        # 2d2b670 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b61d: lea    rsi,[rip+0xedbffc]        # 3c07620 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b624: xor    r9d,r9d
    0x2d2b627: mov    r8d,eax
    0x2d2b62a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2b610);
}

// XP2 pending 0x2d2b630
void ConsiderGovernmentChange::Register() {
    /* XP2 assembly
    0x2d2b630: push   rax
    0x2d2b631: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b636: mov    rcx,QWORD PTR [rax]
    0x2d2b639: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b640: mov    rdx,QWORD PTR [rip+0xde2a29]        # 3b0e070 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde2a60>
    0x2d2b647: mov    esi,0xb6bfb191
    0x2d2b64c: mov    rdi,rax
    0x2d2b64f: pop    rax
    0x2d2b650: jmp    rcx
    */
    xp2::unimplemented(0x2d2b630);
}

// XP2 pending 0x2d2b6f0
ConsiderGovernmentChange::~ConsiderGovernmentChange() {
    /* XP2 assembly
    0x2d2b6f0: push   rbx
    0x2d2b6f1: mov    rbx,rdi
    0x2d2b6f4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b6f9: mov    rdi,rbx
    0x2d2b6fc: pop    rbx
    0x2d2b6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b6f0);
}

} // namespace xp2::GameCore::Reporting::Notification
