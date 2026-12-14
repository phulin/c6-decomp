#include "xp2/GameCore/Reporting/Notification/ChooseCivic.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d29a50
GameCore::Reporting::Notification::Instance * ChooseCivic::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d29a50: mov    eax,edx
    0x2d29a52: mov    ecx,esi
    0x2d29a54: mov    edx,edi
    0x2d29a56: lea    rdi,[rip+0xb3]        # 2d29b10 <GameCore::Reporting::Notification::ChooseCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d29a5d: lea    rsi,[rip+0xedd9dc]        # 3c07440 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d29a64: xor    r9d,r9d
    0x2d29a67: mov    r8d,eax
    0x2d29a6a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d29a50);
}

// XP2 pending 0x2d29a70
void ChooseCivic::Register() {
    /* XP2 assembly
    0x2d29a70: push   rax
    0x2d29a71: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d29a76: mov    rcx,QWORD PTR [rax]
    0x2d29a79: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d29a80: mov    rdx,QWORD PTR [rip+0xde9e11]        # 3b13898 <GameCore::Reporting::Notification::ChooseCivic::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde9e48>
    0x2d29a87: mov    esi,0xe1d3d3ac
    0x2d29a8c: mov    rdi,rax
    0x2d29a8f: pop    rax
    0x2d29a90: jmp    rcx
    */
    xp2::unimplemented(0x2d29a70);
}

// XP2 pending 0x2d29bd0
ChooseCivic::~ChooseCivic() {
    /* XP2 assembly
    0x2d29bd0: push   rbx
    0x2d29bd1: mov    rbx,rdi
    0x2d29bd4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29bd9: mov    rdi,rbx
    0x2d29bdc: pop    rbx
    0x2d29bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29bd0);
}

} // namespace xp2::GameCore::Reporting::Notification
