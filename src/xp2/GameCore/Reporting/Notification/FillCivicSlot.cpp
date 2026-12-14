#include "xp2/GameCore/Reporting/Notification/FillCivicSlot.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2c8f0
FillCivicSlot::FillCivicSlot() {
    /* XP2 assembly
    0x2d2c8f0: push   rbx
    0x2d2c8f1: mov    rbx,rdi
    0x2d2c8f4: mov    esi,0x6331a2b6
    0x2d2c8f9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2c8fe: mov    rax,QWORD PTR [rip+0xdde4d3]        # 3b0add8 <vtable for GameCore::Reporting::Notification::FillCivicSlot+0x15158>
    0x2d2c905: add    rax,0x10
    0x2d2c909: mov    QWORD PTR [rbx],rax
    0x2d2c90c: pop    rbx
    0x2d2c90d: ret
    */
    xp2::unimplemented(0x2d2c8f0);
}

// XP2 pending 0x2d2ca00
GameCore::Reporting::Notification::Instance * FillCivicSlot::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2ca00: mov    eax,edx
    0x2d2ca02: mov    ecx,esi
    0x2d2ca04: mov    edx,edi
    0x2d2ca06: lea    rdi,[rip+0x53]        # 2d2ca60 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2ca0d: lea    rsi,[rip+0xedacac]        # 3c076c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ca14: xor    r9d,r9d
    0x2d2ca17: mov    r8d,eax
    0x2d2ca1a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2ca00);
}

// XP2 pending 0x2d2ca20
void FillCivicSlot::Register() {
    /* XP2 assembly
    0x2d2ca20: push   rax
    0x2d2ca21: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ca26: mov    rcx,QWORD PTR [rax]
    0x2d2ca29: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ca30: mov    rdx,QWORD PTR [rip+0xde6519]        # 3b12f50 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6550>
    0x2d2ca37: mov    esi,0x6331a2b6
    0x2d2ca3c: mov    rdi,rax
    0x2d2ca3f: pop    rax
    0x2d2ca40: jmp    rcx
    */
    xp2::unimplemented(0x2d2ca20);
}

// XP2 pending 0x2d2cb00
FillCivicSlot::~FillCivicSlot() {
    /* XP2 assembly
    0x2d2cb00: push   rbx
    0x2d2cb01: mov    rbx,rdi
    0x2d2cb04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2cb09: mov    rdi,rbx
    0x2d2cb0c: pop    rbx
    0x2d2cb0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2cb00);
}

} // namespace xp2::GameCore::Reporting::Notification
