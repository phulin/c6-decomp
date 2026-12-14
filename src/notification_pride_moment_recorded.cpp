#include "c6/notification_pride_moment_recorded.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.BaseDuplicate(other) && candidate.Integer(0x68081e66) == other.Integer(0x68081e66);
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PrideMomentRecorded
// XP2 pending 0x2d31790
GameCore::Reporting::Notification::PrideMomentRecorded::~PrideMomentRecorded() {
    /* XP2 assembly
    0x2d31790: push   rbx
    0x2d31791: mov    rbx,rdi
    0x2d31794: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d31799: mov    rdi,rbx
    0x2d3179c: pop    rbx
    0x2d3179d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d31790";
}
// XP2 pending 0x2d31620
GameCore::Reporting::Notification::PrideMomentRecorded::PrideMomentRecorded() {
    /* XP2 assembly
    0x2d31620: push   rbx
    0x2d31621: mov    rbx,rdi
    0x2d31624: mov    esi,0xc19b649
    0x2d31629: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d3162e: mov    rax,QWORD PTR [rip+0xdd75b3]        # 3b08be8 <vtable for GameCore::Reporting::Notification::PrideMomentRecorded+0x126c8>
    0x2d31635: add    rax,0x10
    0x2d31639: mov    QWORD PTR [rbx],rax
    0x2d3163c: pop    rbx
    0x2d3163d: ret
    */
    throw "TODO: reconstruct 0x2d31620";
}
// XP2 pending 0x2d316b0
void GameCore::Reporting::Notification::PrideMomentRecorded::Register() {
    /* XP2 assembly
    0x2d316b0: push   rax
    0x2d316b1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d316b6: mov    rcx,QWORD PTR [rax]
    0x2d316b9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d316c0: mov    rdx,QWORD PTR [rip+0xde49b1]        # 3b16078 <GameCore::Reporting::Notification::PrideMomentRecorded::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde4998>
    0x2d316c7: mov    esi,0xc19b649
    0x2d316cc: mov    rdi,rax
    0x2d316cf: pop    rax
    0x2d316d0: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d316b0";
}
// XP2 pending 0x2d316e0
GameCore::Reporting::Notification::Instance * GameCore::Reporting::Notification::PrideMomentRecorded::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d316e0: mov    r9,rcx
    0x2d316e3: mov    eax,edx
    0x2d316e5: mov    ecx,esi
    0x2d316e7: mov    edx,edi
    0x2d316e9: lea    rdi,[rip+0x20]        # 2d31710 <GameCore::Reporting::Notification::PrideMomentRecorded::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d316f0: lea    rsi,[rip+0xed6179]        # 3c07870 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d316f7: mov    r8d,eax
    0x2d316fa: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    throw "TODO: reconstruct 0x2d316e0";
}
#endif // XP2 scaffold
