#include "xp2/GameCore/Reporting/Notification/GovernorAppointment.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2ce90
GovernorAppointment::GovernorAppointment() {
    /* XP2 assembly
    0x2d2ce90: push   rbx
    0x2d2ce91: mov    rbx,rdi
    0x2d2ce94: mov    esi,0x77af5297
    0x2d2ce99: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ce9e: mov    rax,QWORD PTR [rip+0xdeaf4b]        # 3b17df0 <vtable for GameCore::Reporting::Notification::GovernorAppointment+0x21f00>
    0x2d2cea5: add    rax,0x10
    0x2d2cea9: mov    QWORD PTR [rbx],rax
    0x2d2ceac: pop    rbx
    0x2d2cead: ret
    */
    xp2::unimplemented(0x2d2ce90);
}

// XP2 pending 0x2d2cf50
GameCore::Reporting::Notification::Instance * GovernorAppointment::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2cf50: mov    eax,edx
    0x2d2cf52: mov    ecx,esi
    0x2d2cf54: mov    edx,edi
    0x2d2cf56: lea    rdi,[rip+0x53]        # 2d2cfb0 <GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cf5d: lea    rsi,[rip+0xeda7bc]        # 3c07720 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cf64: xor    r9d,r9d
    0x2d2cf67: mov    r8d,eax
    0x2d2cf6a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2cf50);
}

// XP2 pending 0x2d2cf70
void GovernorAppointment::Register() {
    /* XP2 assembly
    0x2d2cf70: push   rax
    0x2d2cf71: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cf76: mov    rcx,QWORD PTR [rax]
    0x2d2cf79: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cf80: mov    rdx,QWORD PTR [rip+0xdf4fe1]        # 3b21f68 <GameCore::Reporting::Notification::GovernorAppointment::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf5018>
    0x2d2cf87: mov    esi,0x77af5297
    0x2d2cf8c: mov    rdi,rax
    0x2d2cf8f: pop    rax
    0x2d2cf90: jmp    rcx
    */
    xp2::unimplemented(0x2d2cf70);
}

// XP2 pending 0x2d2d030
GovernorAppointment::~GovernorAppointment() {
    /* XP2 assembly
    0x2d2d030: push   rbx
    0x2d2d031: mov    rbx,rdi
    0x2d2d034: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d039: mov    rdi,rbx
    0x2d2d03c: pop    rbx
    0x2d2d03d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2d030);
}

} // namespace xp2::GameCore::Reporting::Notification
