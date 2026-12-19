#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2a4b0
CityRangeAttack::CityRangeAttack() : Instance(Instance::Construct(0xb9985c59)) {}

// XP2 pending 0x2d2a580
GameCore::Reporting::Notification::Instance * CityRangeAttack::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2a580: mov    eax,edx
    0x2d2a582: mov    ecx,esi
    0x2d2a584: mov    edx,edi
    0x2d2a586: lea    rdi,[rip+0x53]        # 2d2a5e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2a58d: lea    rsi,[rip+0xedcf6c]        # 3c07500 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2a594: xor    r9d,r9d
    0x2d2a597: mov    r8d,eax
    0x2d2a59a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2a580);
}

// XP2 pending 0x2d2a5a0
void CityRangeAttack::Register() {
    /* XP2 assembly
    0x2d2a5a0: push   rax
    0x2d2a5a1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2a5a6: mov    rcx,QWORD PTR [rax]
    0x2d2a5a9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2a5b0: mov    rdx,QWORD PTR [rip+0xdf1329]        # 3b1b8e0 <GameCore::Reporting::Notification::CityRangeAttack::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdf1360>
    0x2d2a5b7: mov    esi,0xb9985c59
    0x2d2a5bc: mov    rdi,rax
    0x2d2a5bf: pop    rax
    0x2d2a5c0: jmp    rcx
    */
    ::xp2::unimplemented(0x2d2a5a0);
}

// Linux XP2 RVA 0x2d2b520
ConsiderGovernmentChange::ConsiderGovernmentChange() : Instance(Instance::Construct(0xb6bfb191)) {}

// XP2 pending 0x2d2b610
GameCore::Reporting::Notification::Instance * ConsiderGovernmentChange::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2b610: mov    eax,edx
    0x2d2b612: mov    ecx,esi
    0x2d2b614: mov    edx,edi
    0x2d2b616: lea    rdi,[rip+0x53]        # 2d2b670 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2b61d: lea    rsi,[rip+0xedbffc]        # 3c07620 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2b624: xor    r9d,r9d
    0x2d2b627: mov    r8d,eax
    0x2d2b62a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2b610);
}

// XP2 pending 0x2d2b630
void ConsiderGovernmentChange::Register() {
    /* XP2 assembly
    0x2d2b630: push   rax
    0x2d2b631: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2b636: mov    rcx,QWORD PTR [rax]
    0x2d2b639: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2b640: mov    rdx,QWORD PTR [rip+0xde2a29]        # 3b0e070 <GameCore::Reporting::Notification::ConsiderGovernmentChange::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde2a60>
    0x2d2b647: mov    esi,0xb6bfb191
    0x2d2b64c: mov    rdi,rax
    0x2d2b64f: pop    rax
    0x2d2b650: jmp    rcx
    */
    ::xp2::unimplemented(0x2d2b630);
}

// Linux XP2 RVA 0x2d2c8f0
FillCivicSlot::FillCivicSlot() : Instance(Instance::Construct(0x6331a2b6)) {}

// XP2 pending 0x2d2ca00
GameCore::Reporting::Notification::Instance * FillCivicSlot::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2ca00: mov    eax,edx
    0x2d2ca02: mov    ecx,esi
    0x2d2ca04: mov    edx,edi
    0x2d2ca06: lea    rdi,[rip+0x53]        # 2d2ca60 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2ca0d: lea    rsi,[rip+0xedacac]        # 3c076c0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2ca14: xor    r9d,r9d
    0x2d2ca17: mov    r8d,eax
    0x2d2ca1a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2ca00);
}

// XP2 pending 0x2d2ca20
void FillCivicSlot::Register() {
    /* XP2 assembly
    0x2d2ca20: push   rax
    0x2d2ca21: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2ca26: mov    rcx,QWORD PTR [rax]
    0x2d2ca29: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2ca30: mov    rdx,QWORD PTR [rip+0xde6519]        # 3b12f50 <GameCore::Reporting::Notification::FillCivicSlot::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xde6550>
    0x2d2ca37: mov    esi,0x6331a2b6
    0x2d2ca3c: mov    rdi,rax
    0x2d2ca3f: pop    rax
    0x2d2ca40: jmp    rcx
    */
    ::xp2::unimplemented(0x2d2ca20);
}

// Linux XP2 RVA 0x2d2cb20
ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Instance::Construct(0x1084acd)) {}

// XP2 pending 0x2d2cbd0
void ForeignCityBecameFreeCity::Register() {
    /* XP2 assembly
    0x2d2cbd0: push   rax
    0x2d2cbd1: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2d2cbd6: mov    rcx,QWORD PTR [rax]
    0x2d2cbd9: mov    rcx,QWORD PTR [rcx+0xd8]
    0x2d2cbe0: mov    rdx,QWORD PTR [rip+0xdebb59]        # 3b18740 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)+0xdebb40>
    0x2d2cbe7: mov    esi,0x1084acd
    0x2d2cbec: mov    rdi,rax
    0x2d2cbef: pop    rax
    0x2d2cbf0: jmp    rcx
    */
    ::xp2::unimplemented(0x2d2cbd0);
}

// XP2 pending 0x2d2cc00
GameCore::Reporting::Notification::Instance * ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2cc00: mov    r9,rcx
    0x2d2cc03: mov    eax,edx
    0x2d2cc05: mov    ecx,esi
    0x2d2cc07: mov    edx,edi
    0x2d2cc09: lea    rdi,[rip+0x20]        # 2d2cc30 <GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2cc10: lea    rsi,[rip+0xedaac9]        # 3c076e0 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2cc17: mov    r8d,eax
    0x2d2cc1a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2cc00);
}

} // namespace GameCore::Reporting::Notification
