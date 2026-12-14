#include "xp2/GameCore/Reporting/Notification/ConsiderRazeCity.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2b710
ConsiderRazeCity::ConsiderRazeCity() {
    /* XP2 assembly
    0x2d2b710: push   rbx
    0x2d2b711: mov    rbx,rdi
    0x2d2b714: mov    esi,0xdac0133b
    0x2d2b719: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b71e: mov    rax,QWORD PTR [rip+0xdef65b]        # 3b1ad80 <vtable for GameCore::Reporting::Notification::ConsiderRazeCity+0x25440>
    0x2d2b725: add    rax,0x10
    0x2d2b729: mov    QWORD PTR [rbx],rax
    0x2d2b72c: pop    rbx
    0x2d2b72d: ret
    */
    xp2::unimplemented(0x2d2b710);
}

// XP2 pending 0x2d2b830
GameCore::Reporting::Notification::Instance * ConsiderRazeCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2b830: mov    eax,edx
    0x2d2b832: mov    ecx,esi
    0x2d2b834: mov    edx,edi
    0x2d2b836: lea    rdi,[rip+0x53]        # 2d2b890 <GameCore::Reporting::Notification::ConsiderRazeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b83d: lea    rsi,[rip+0xedbdfc]        # 3c07640 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b844: xor    r9d,r9d
    0x2d2b847: mov    r8d,eax
    0x2d2b84a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2b830);
}

// XP2 pending 0x2d2b850
void ConsiderRazeCity::Register() {
    /* XP2 assembly
    0x2d2b850: push   rax
    0x2d2b851: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b856: mov    rcx,QWORD PTR [rax]
    0x2d2b859: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b860: mov    rdx,QWORD PTR [rip+0xde24e1]        # 3b0dd48 <GameCore::Reporting::Notification::ConsiderRazeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde2518>
    0x2d2b867: mov    esi,0xdac0133b
    0x2d2b86c: mov    rdi,rax
    0x2d2b86f: pop    rax
    0x2d2b870: jmp    rcx
    */
    xp2::unimplemented(0x2d2b850);
}

// XP2 pending 0x2d2b910
ConsiderRazeCity::~ConsiderRazeCity() {
    /* XP2 assembly
    0x2d2b910: push   rbx
    0x2d2b911: mov    rbx,rdi
    0x2d2b914: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b919: mov    rdi,rbx
    0x2d2b91c: pop    rbx
    0x2d2b91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2b910);
}

} // namespace xp2::GameCore::Reporting::Notification
