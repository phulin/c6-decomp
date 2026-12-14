#include "xp2/GameCore/Reporting/Notification/ChooseCityProduction.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d29880
GameCore::Reporting::Notification::Instance * ChooseCityProduction::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d29880: mov    eax,edx
    0x2d29882: mov    ecx,esi
    0x2d29884: mov    edx,edi
    0x2d29886: lea    rdi,[rip+0x53]        # 2d298e0 <GameCore::Reporting::Notification::ChooseCityProduction::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2988d: lea    rsi,[rip+0xeddb8c]        # 3c07420 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29894: xor    r9d,r9d
    0x2d29897: mov    r8d,eax
    0x2d2989a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d29880);
}

// XP2 pending 0x2d298a0
void ChooseCityProduction::Register() {
    /* XP2 assembly
    0x2d298a0: push   rax
    0x2d298a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d298a6: mov    rcx,QWORD PTR [rax]
    0x2d298a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d298b0: mov    rdx,QWORD PTR [rip+0xdf5c39]        # 3b1f4f0 <GameCore::Reporting::Notification::ChooseCityProduction::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf5c70>
    0x2d298b7: mov    esi,0x40fb81ed
    0x2d298bc: mov    rdi,rax
    0x2d298bf: pop    rax
    0x2d298c0: jmp    rcx
    */
    xp2::unimplemented(0x2d298a0);
}

// XP2 pending 0x2d29960
ChooseCityProduction::~ChooseCityProduction() {
    /* XP2 assembly
    0x2d29960: push   rbx
    0x2d29961: mov    rbx,rdi
    0x2d29964: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29969: mov    rdi,rbx
    0x2d2996c: pop    rbx
    0x2d2996d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29960);
}

} // namespace xp2::GameCore::Reporting::Notification
