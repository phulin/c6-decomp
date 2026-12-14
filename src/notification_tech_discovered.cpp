#include "c6/notification_tech_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::TechDiscovered
// XP2 pending 0x2d321e0
GameCore::Reporting::Notification::TechDiscovered::~TechDiscovered() {
    /* XP2 assembly
    0x2d321e0: push   rbx
    0x2d321e1: mov    rbx,rdi
    0x2d321e4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d321e9: mov    rdi,rbx
    0x2d321ec: pop    rbx
    0x2d321ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d321e0";
}
// XP2 pending 0x2d32070
GameCore::Reporting::Notification::TechDiscovered::TechDiscovered() {
    /* XP2 assembly
    0x2d32070: push   rbx
    0x2d32071: mov    rbx,rdi
    0x2d32074: mov    esi,0x715a6581
    0x2d32079: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d3207e: mov    rax,QWORD PTR [rip+0xdd81e3]        # 3b0a268 <vtable for GameCore::Reporting::Notification::TechDiscovered+0x13ad8>
    0x2d32085: add    rax,0x10
    0x2d32089: mov    QWORD PTR [rbx],rax
    0x2d3208c: pop    rbx
    0x2d3208d: ret
    */
    throw "TODO: reconstruct 0x2d32070";
}
// XP2 pending 0x2d32120
void GameCore::Reporting::Notification::TechDiscovered::Register() {
    /* XP2 assembly
    0x2d32120: push   rax
    0x2d32121: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d32126: mov    rcx,QWORD PTR [rax]
    0x2d32129: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d32130: mov    rdx,QWORD PTR [rip+0xdea061]        # 3b1c198 <GameCore::Reporting::Notification::TechDiscovered::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdea098>
    0x2d32137: mov    esi,0x715a6581
    0x2d3213c: mov    rdi,rax
    0x2d3213f: pop    rax
    0x2d32140: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d32120";
}
// XP2 pending 0x2d32100
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::TechDiscovered::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d32100: mov    r9,rcx
    0x2d32103: mov    eax,edx
    0x2d32105: mov    ecx,esi
    0x2d32107: mov    edx,edi
    0x2d32109: lea    rdi,[rip+0x50]        # 2d32160 <GameCore::Reporting::Notification::TechDiscovered::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d32110: lea    rsi,[rip+0xed57b9]        # 3c078d0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d32117: mov    r8d,eax
    0x2d3211a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d32100";
}
#endif // XP2 scaffold
