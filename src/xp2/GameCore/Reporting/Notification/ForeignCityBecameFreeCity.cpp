#include "xp2/GameCore/Reporting/Notification/ForeignCityBecameFreeCity.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2cb20
ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() {
    /* XP2 assembly
    0x2d2cb20: push   rbx
    0x2d2cb21: mov    rbx,rdi
    0x2d2cb24: mov    esi,0x1084acd
    0x2d2cb29: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2cb2e: mov    rax,QWORD PTR [rip+0xde61d3]        # 3b12d08 <vtable for GameCore::Reporting::Notification::ForeignCityBecameFreeCity+0x1cfb8>
    0x2d2cb35: add    rax,0x10
    0x2d2cb39: mov    QWORD PTR [rbx],rax
    0x2d2cb3c: pop    rbx
    0x2d2cb3d: ret
    */
    xp2::unimplemented(0x2d2cb20);
}

// XP2 pending 0x2d2cbd0
void ForeignCityBecameFreeCity::Register() {
    /* XP2 assembly
    0x2d2cbd0: push   rax
    0x2d2cbd1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cbd6: mov    rcx,QWORD PTR [rax]
    0x2d2cbd9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cbe0: mov    rdx,QWORD PTR [rip+0xdebb59]        # 3b18740 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdebb40>
    0x2d2cbe7: mov    esi,0x1084acd
    0x2d2cbec: mov    rdi,rax
    0x2d2cbef: pop    rax
    0x2d2cbf0: jmp    rcx
    */
    xp2::unimplemented(0x2d2cbd0);
}

// XP2 pending 0x2d2cc00
GameCore::Reporting::Notification::Instance * ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2cc00: mov    r9,rcx
    0x2d2cc03: mov    eax,edx
    0x2d2cc05: mov    ecx,esi
    0x2d2cc07: mov    edx,edi
    0x2d2cc09: lea    rdi,[rip+0x20]        # 2d2cc30 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cc10: lea    rsi,[rip+0xedaac9]        # 3c076e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cc17: mov    r8d,eax
    0x2d2cc1a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2cc00);
}

// XP2 pending 0x2d2ccb0
ForeignCityBecameFreeCity::~ForeignCityBecameFreeCity() {
    /* XP2 assembly
    0x2d2ccb0: push   rbx
    0x2d2ccb1: mov    rbx,rdi
    0x2d2ccb4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ccb9: mov    rdi,rbx
    0x2d2ccbc: pop    rbx
    0x2d2ccbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2ccb0);
}

} // namespace xp2::GameCore::Reporting::Notification
