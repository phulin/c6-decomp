#include "c6/notification_emergency_happenings.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2c6f0
bool EmergencyHappenings::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::EmergencyHappenings
// XP2 pending 0x2d2c8d0
GameCore::Reporting::Notification::EmergencyHappenings::~EmergencyHappenings() {
    /* XP2 assembly
    0x2d2c8d0: push   rbx
    0x2d2c8d1: mov    rbx,rdi
    0x2d2c8d4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2c8d9: mov    rdi,rbx
    0x2d2c8dc: pop    rbx
    0x2d2c8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2c8d0";
}
// XP2 pending 0x2d2c6d0
GameCore::Reporting::Notification::EmergencyHappenings::EmergencyHappenings() {
    /* XP2 assembly
    0x2d2c6d0: push   rbx
    0x2d2c6d1: mov    rbx,rdi
    0x2d2c6d4: mov    esi,0xcb8684ca
    0x2d2c6d9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2c6de: mov    rax,QWORD PTR [rip+0xddc9fb]        # 3b090e0 <vtable for GameCore::Reporting::Notification::EmergencyHappenings+0x13530>
    0x2d2c6e5: add    rax,0x10
    0x2d2c6e9: mov    QWORD PTR [rbx],rax
    0x2d2c6ec: pop    rbx
    0x2d2c6ed: ret
    */
    throw "TODO: reconstruct 0x2d2c6d0";
}
// XP2 pending 0x2d2c7d0
void GameCore::Reporting::Notification::EmergencyHappenings::Register() {
    /* XP2 assembly
    0x2d2c7d0: push   rbx
    0x2d2c7d1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c7d6: mov    rcx,QWORD PTR [rax]
    0x2d2c7d9: mov    rbx,QWORD PTR [rip+0xdeb1e0]        # 3b179c0 <GameCore::Reporting::Notification::EmergencyHappenings::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdeb210>
    0x2d2c7e0: mov    esi,0xb5dc4ce3
    0x2d2c7e5: mov    rdi,rax
    0x2d2c7e8: mov    rdx,rbx
    0x2d2c7eb: call   QWORD PTR [rcx+0xd8]
    0x2d2c7f1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c7f6: mov    rcx,QWORD PTR [rax]
    0x2d2c7f9: mov    esi,0x2ddcd4d1
    0x2d2c7fe: mov    rdi,rax
    0x2d2c801: mov    rdx,rbx
    0x2d2c804: call   QWORD PTR [rcx+0xd8]
    0x2d2c80a: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c80f: mov    rcx,QWORD PTR [rax]
    0x2d2c812: mov    esi,0x72845674
    0x2d2c817: mov    rdi,rax
    0x2d2c81a: mov    rdx,rbx
    0x2d2c81d: call   QWORD PTR [rcx+0xd8]
    0x2d2c823: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2c828: mov    rcx,QWORD PTR [rax]
    0x2d2c82b: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2c832: mov    esi,0x8c168dfc
    0x2d2c837: mov    rdi,rax
    0x2d2c83a: mov    rdx,rbx
    0x2d2c83d: pop    rbx
    0x2d2c83e: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2c7d0";
}
// XP2 pending 0x2d2c7b0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::EmergencyHappenings::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2c7b0: mov    r9,rcx
    0x2d2c7b3: mov    eax,edx
    0x2d2c7b5: mov    ecx,esi
    0x2d2c7b7: mov    edx,edi
    0x2d2c7b9: lea    rdi,[rip+0x90]        # 2d2c850 <GameCore::Reporting::Notification::EmergencyHappenings::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2c7c0: lea    rsi,[rip+0xedaed9]        # 3c076a0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2c7c7: mov    r8d,eax
    0x2d2c7ca: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2c7b0";
}
#endif // XP2 scaffold
