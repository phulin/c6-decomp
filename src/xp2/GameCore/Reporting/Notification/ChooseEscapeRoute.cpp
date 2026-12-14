#include "xp2/GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d29d80
ChooseEscapeRoute::ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29d80: push   rbx
    0x2d29d81: mov    rbx,rdi
    0x2d29d84: mov    esi,0x23d49db5
    0x2d29d89: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d29d8e: mov    rax,QWORD PTR [rip+0xdf6713]        # 3b204a8 <vtable for GameCore::Reporting::Notification::ChooseEscapeRoute+0x2b6c8>
    0x2d29d95: add    rax,0x10
    0x2d29d99: mov    QWORD PTR [rbx],rax
    0x2d29d9c: pop    rbx
    0x2d29d9d: ret
    */
    xp2::unimplemented(0x2d29d80);
}

// XP2 pending 0x2d29e20
GameCore::Reporting::Notification::Instance * ChooseEscapeRoute::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d29e20: mov    eax,edx
    0x2d29e22: mov    ecx,esi
    0x2d29e24: mov    edx,edi
    0x2d29e26: lea    rdi,[rip+0x53]        # 2d29e80 <GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29e2d: lea    rsi,[rip+0xedd64c]        # 3c07480 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29e34: xor    r9d,r9d
    0x2d29e37: mov    r8d,eax
    0x2d29e3a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d29e20);
}

// XP2 pending 0x2d29e40
void ChooseEscapeRoute::Register() {
    /* XP2 assembly
    0x2d29e40: push   rax
    0x2d29e41: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29e46: mov    rcx,QWORD PTR [rax]
    0x2d29e49: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29e50: mov    rdx,QWORD PTR [rip+0xdece69]        # 3b16cc0 <GameCore::Reporting::Notification::ChooseEscapeRoute::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdecea0>
    0x2d29e57: mov    esi,0x23d49db5
    0x2d29e5c: mov    rdi,rax
    0x2d29e5f: pop    rax
    0x2d29e60: jmp    rcx
    */
    xp2::unimplemented(0x2d29e40);
}

// XP2 pending 0x2d29f00
ChooseEscapeRoute::~ChooseEscapeRoute() {
    /* XP2 assembly
    0x2d29f00: push   rbx
    0x2d29f01: mov    rbx,rdi
    0x2d29f04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29f09: mov    rdi,rbx
    0x2d29f0c: pop    rbx
    0x2d29f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29f00);
}

} // namespace xp2::GameCore::Reporting::Notification
