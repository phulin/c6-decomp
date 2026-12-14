#include "c6/notification_dedication_quest.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2b950
bool DedicationQuest::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::DedicationQuest
// XP2 pending 0x2d2baf0
GameCore::Reporting::Notification::DedicationQuest::~DedicationQuest() {
    /* XP2 assembly
    0x2d2baf0: push   rbx
    0x2d2baf1: mov    rbx,rdi
    0x2d2baf4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2baf9: mov    rdi,rbx
    0x2d2bafc: pop    rbx
    0x2d2bafd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d2baf0";
}
// XP2 pending 0x2d2b930
GameCore::Reporting::Notification::DedicationQuest::DedicationQuest() {
    /* XP2 assembly
    0x2d2b930: push   rbx
    0x2d2b931: mov    rbx,rdi
    0x2d2b934: mov    esi,0xcb8684ca
    0x2d2b939: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b93e: mov    rax,QWORD PTR [rip+0xddb2db]        # 3b06c20 <vtable for GameCore::Reporting::Notification::DedicationQuest+0x11210>
    0x2d2b945: add    rax,0x10
    0x2d2b949: mov    QWORD PTR [rbx],rax
    0x2d2b94c: pop    rbx
    0x2d2b94d: ret
    */
    throw "TODO: reconstruct 0x2d2b930";
}
// XP2 pending 0x2d2ba30
void GameCore::Reporting::Notification::DedicationQuest::Register() {
    /* XP2 assembly
    0x2d2ba30: push   rax
    0x2d2ba31: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ba36: mov    rcx,QWORD PTR [rax]
    0x2d2ba39: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ba40: mov    rdx,QWORD PTR [rip+0xdec639]        # 3b18080 <GameCore::Reporting::Notification::DedicationQuest::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdec670>
    0x2d2ba47: mov    esi,0xb620cc6a
    0x2d2ba4c: mov    rdi,rax
    0x2d2ba4f: pop    rax
    0x2d2ba50: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d2ba30";
}
// XP2 pending 0x2d2ba10
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::DedicationQuest::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2ba10: mov    r9,rcx
    0x2d2ba13: mov    eax,edx
    0x2d2ba15: mov    ecx,esi
    0x2d2ba17: mov    edx,edi
    0x2d2ba19: lea    rdi,[rip+0x50]        # 2d2ba70 <GameCore::Reporting::Notification::DedicationQuest::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2ba20: lea    rsi,[rip+0xedbc39]        # 3c07660 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ba27: mov    r8d,eax
    0x2d2ba2a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d2ba10";
}
#endif // XP2 scaffold
