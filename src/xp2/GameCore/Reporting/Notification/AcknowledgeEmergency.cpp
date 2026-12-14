#include "xp2/GameCore/Reporting/Notification/AcknowledgeEmergency.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d28e10
AcknowledgeEmergency::AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28e10: push   rbx
    0x2d28e11: mov    rbx,rdi
    0x2d28e14: mov    esi,0x7dc3b971
    0x2d28e19: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d28e1e: mov    rax,QWORD PTR [rip+0xde060b]        # 3b09430 <vtable for GameCore::Reporting::Notification::AcknowledgeEmergency+0x14cd0>
    0x2d28e25: add    rax,0x10
    0x2d28e29: mov    QWORD PTR [rbx],rax
    0x2d28e2c: pop    rbx
    0x2d28e2d: ret
    */
    xp2::unimplemented(0x2d28e10);
}

// XP2 pending 0x2d28eb0
GameCore::Reporting::Notification::Instance * AcknowledgeEmergency::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d28eb0: mov    eax,edx
    0x2d28eb2: mov    ecx,esi
    0x2d28eb4: mov    edx,edi
    0x2d28eb6: lea    rdi,[rip+0x53]        # 2d28f10 <GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d28ebd: lea    rsi,[rip+0xede4bc]        # 3c07380 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d28ec4: xor    r9d,r9d
    0x2d28ec7: mov    r8d,eax
    0x2d28eca: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d28eb0);
}

// XP2 pending 0x2d28ed0
void AcknowledgeEmergency::Register() {
    /* XP2 assembly
    0x2d28ed0: push   rax
    0x2d28ed1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d28ed6: mov    rcx,QWORD PTR [rax]
    0x2d28ed9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d28ee0: mov    rdx,QWORD PTR [rip+0xddfb39]        # 3b08a20 <GameCore::Reporting::Notification::AcknowledgeEmergency::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xddfb70>
    0x2d28ee7: mov    esi,0x7dc3b971
    0x2d28eec: mov    rdi,rax
    0x2d28eef: pop    rax
    0x2d28ef0: jmp    rcx
    */
    xp2::unimplemented(0x2d28ed0);
}

// XP2 pending 0x2d28fc0
AcknowledgeEmergency::~AcknowledgeEmergency() {
    /* XP2 assembly
    0x2d28fc0: push   rbx
    0x2d28fc1: mov    rbx,rdi
    0x2d28fc4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d28fc9: mov    rdi,rbx
    0x2d28fcc: pop    rbx
    0x2d28fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d28fc0);
}

} // namespace xp2::GameCore::Reporting::Notification
