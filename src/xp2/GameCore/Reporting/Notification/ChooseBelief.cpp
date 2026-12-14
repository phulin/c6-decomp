#include "xp2/GameCore/Reporting/Notification/ChooseBelief.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d295e0
ChooseBelief::ChooseBelief() {
    /* XP2 assembly
    0x2d295e0: push   rbx
    0x2d295e1: mov    rbx,rdi
    0x2d295e4: mov    esi,0x276cf66c
    0x2d295e9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d295ee: mov    rax,QWORD PTR [rip+0xdf27d3]        # 3b1bdc8 <vtable for GameCore::Reporting::Notification::ChooseBelief+0x27328>
    0x2d295f5: add    rax,0x10
    0x2d295f9: mov    QWORD PTR [rbx],rax
    0x2d295fc: pop    rbx
    0x2d295fd: ret
    */
    xp2::unimplemented(0x2d295e0);
}

// XP2 pending 0x2d296a0
GameCore::Reporting::Notification::Instance * ChooseBelief::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d296a0: mov    eax,edx
    0x2d296a2: mov    ecx,esi
    0x2d296a4: mov    edx,edi
    0x2d296a6: lea    rdi,[rip+0x53]        # 2d29700 <GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d296ad: lea    rsi,[rip+0xeddd4c]        # 3c07400 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d296b4: xor    r9d,r9d
    0x2d296b7: mov    r8d,eax
    0x2d296ba: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d296a0);
}

// XP2 pending 0x2d296c0
void ChooseBelief::Register() {
    /* XP2 assembly
    0x2d296c0: push   rax
    0x2d296c1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d296c6: mov    rcx,QWORD PTR [rax]
    0x2d296c9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d296d0: mov    rdx,QWORD PTR [rip+0xdeb639]        # 3b14d10 <GameCore::Reporting::Notification::ChooseBelief::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdeb670>
    0x2d296d7: mov    esi,0x276cf66c
    0x2d296dc: mov    rdi,rax
    0x2d296df: pop    rax
    0x2d296e0: jmp    rcx
    */
    xp2::unimplemented(0x2d296c0);
}

// XP2 pending 0x2d29780
ChooseBelief::~ChooseBelief() {
    /* XP2 assembly
    0x2d29780: push   rbx
    0x2d29781: mov    rbx,rdi
    0x2d29784: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d29789: mov    rdi,rbx
    0x2d2978c: pop    rbx
    0x2d2978d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d29780);
}

} // namespace xp2::GameCore::Reporting::Notification
