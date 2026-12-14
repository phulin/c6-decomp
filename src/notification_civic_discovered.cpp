#include "c6/notification_civic_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2a6a0
bool CivicDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CivicDiscovered
// XP2 pending 0x2d2a7f0
GameCore::Reporting::Notification::CivicDiscovered::~CivicDiscovered() {
    /* XP2 assembly
    0x2d2a7f0: push   rbx
    0x2d2a7f1: mov    rbx,rdi
    0x2d2a7f4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a7f9: mov    rdi,rbx
    0x2d2a7fc: pop    rbx
    0x2d2a7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a7f0";
}
// XP2 pending 0x2d2a680
GameCore::Reporting::Notification::CivicDiscovered::CivicDiscovered() {
    /* XP2 assembly
    0x2d2a680: push   rbx
    0x2d2a681: mov    rbx,rdi
    0x2d2a684: mov    esi,0xb73826b0
    0x2d2a689: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a68e: mov    rax,QWORD PTR [rip+0xded1a3]        # 3b17838 <vtable for GameCore::Reporting::Notification::CivicDiscovered+0x22648>
    0x2d2a695: add    rax,0x10
    0x2d2a699: mov    QWORD PTR [rbx],rax
    0x2d2a69c: pop    rbx
    0x2d2a69d: ret
    */
    throw "TODO: reconstruct 0x2d2a680";
}
// XP2 pending 0x2d2a730
void GameCore::Reporting::Notification::CivicDiscovered::Register() {
    /* XP2 assembly
    0x2d2a730: push   rax
    0x2d2a731: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a736: mov    rcx,QWORD PTR [rax]
    0x2d2a739: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a740: mov    rdx,QWORD PTR [rip+0xdebf49]        # 3b16690 <GameCore::Reporting::Notification::CivicDiscovered::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdebf80>
    0x2d2a747: mov    esi,0xb73826b0
    0x2d2a74c: mov    rdi,rax
    0x2d2a74f: pop    rax
    0x2d2a750: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2a730";
}
// XP2 pending 0x2d2a710
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::CivicDiscovered::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a710: mov    r9,rcx
    0x2d2a713: mov    eax,edx
    0x2d2a715: mov    ecx,esi
    0x2d2a717: mov    edx,edi
    0x2d2a719: lea    rdi,[rip+0x50]        # 2d2a770 <GameCore::Reporting::Notification::CivicDiscovered::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a720: lea    rsi,[rip+0xedcdf9]        # 3c07520 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a727: mov    r8d,eax
    0x2d2a72a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2a710";
}
#endif // XP2 scaffold
