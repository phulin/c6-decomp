#include "xp2/GameCore/Reporting/Notification/GiveInfluenceToken.hpp"

namespace xp2::GameCore::Reporting::Notification {

// XP2 pending 0x2d2ccd0
GiveInfluenceToken::GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ccd0: push   rbx
    0x2d2ccd1: mov    rbx,rdi
    0x2d2ccd4: mov    esi,0x579b28d1
    0x2d2ccd9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2ccde: mov    rax,QWORD PTR [rip+0xddff2b]        # 3b0cc10 <vtable for GameCore::Reporting::Notification::GiveInfluenceToken+0x16df0>
    0x2d2cce5: add    rax,0x10
    0x2d2cce9: mov    QWORD PTR [rbx],rax
    0x2d2ccec: pop    rbx
    0x2d2cced: ret
    */
    xp2::unimplemented(0x2d2ccd0);
}

// XP2 pending 0x2d2cd90
GameCore::Reporting::Notification::Instance * GiveInfluenceToken::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters) {
    /* XP2 assembly
    0x2d2cd90: mov    eax,edx
    0x2d2cd92: mov    ecx,esi
    0x2d2cd94: mov    edx,edi
    0x2d2cd96: lea    rdi,[rip+0x53]        # 2d2cdf0 <GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cd9d: lea    rsi,[rip+0xeda95c]        # 3c07700 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cda4: xor    r9d,r9d
    0x2d2cda7: mov    r8d,eax
    0x2d2cdaa: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    xp2::unimplemented(0x2d2cd90);
}

// XP2 pending 0x2d2cdb0
void GiveInfluenceToken::Register() {
    /* XP2 assembly
    0x2d2cdb0: push   rax
    0x2d2cdb1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cdb6: mov    rcx,QWORD PTR [rax]
    0x2d2cdb9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cdc0: mov    rdx,QWORD PTR [rip+0xde6561]        # 3b13328 <GameCore::Reporting::Notification::GiveInfluenceToken::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6598>
    0x2d2cdc7: mov    esi,0x579b28d1
    0x2d2cdcc: mov    rdi,rax
    0x2d2cdcf: pop    rax
    0x2d2cdd0: jmp    rcx
    */
    xp2::unimplemented(0x2d2cdb0);
}

// XP2 pending 0x2d2ce70
GiveInfluenceToken::~GiveInfluenceToken() {
    /* XP2 assembly
    0x2d2ce70: push   rbx
    0x2d2ce71: mov    rbx,rdi
    0x2d2ce74: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ce79: mov    rdi,rbx
    0x2d2ce7c: pop    rbx
    0x2d2ce7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d2ce70);
}

} // namespace xp2::GameCore::Reporting::Notification
