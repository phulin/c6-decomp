#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Reporting::Notification {

// XP2 pending 0x2d2a4b0
void CityRangeAttack::Construct() {
    /* XP2 assembly
    0x2d2a4b0: push   rbx
    0x2d2a4b1: mov    rbx,rdi
    0x2d2a4b4: mov    esi,0xb9985c59
    0x2d2a4b9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2a4be: mov    rax,QWORD PTR [rip+0xdeb54b]        # 3b15a10 <vtable for GameCore::Reporting::Notification::CityRangeAttack+0x208f0>
    0x2d2a4c5: add    rax,0x10
    0x2d2a4c9: mov    QWORD PTR [rbx],rax
    0x2d2a4cc: pop    rbx
    0x2d2a4cd: ret
    */
    ::xp2::unimplemented(0x2d2a4b0);
}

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

// XP2 pending 0x2d2a660
void CityRangeAttack::Destruct() {
    /* XP2 assembly
    0x2d2a660: push   rbx
    0x2d2a661: mov    rbx,rdi
    0x2d2a664: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2a669: mov    rdi,rbx
    0x2d2a66c: pop    rbx
    0x2d2a66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2a660);
}

// XP2 pending 0x2d2b520
void ConsiderGovernmentChange::Construct() {
    /* XP2 assembly
    0x2d2b520: push   rbx
    0x2d2b521: mov    rbx,rdi
    0x2d2b524: mov    esi,0xb6bfb191
    0x2d2b529: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2b52e: mov    rax,QWORD PTR [rip+0xddd043]        # 3b08578 <vtable for GameCore::Reporting::Notification::ConsiderGovernmentChange+0x12d08>
    0x2d2b535: add    rax,0x10
    0x2d2b539: mov    QWORD PTR [rbx],rax
    0x2d2b53c: pop    rbx
    0x2d2b53d: ret
    */
    ::xp2::unimplemented(0x2d2b520);
}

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

// XP2 pending 0x2d2b6f0
void ConsiderGovernmentChange::Destruct() {
    /* XP2 assembly
    0x2d2b6f0: push   rbx
    0x2d2b6f1: mov    rbx,rdi
    0x2d2b6f4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2b6f9: mov    rdi,rbx
    0x2d2b6fc: pop    rbx
    0x2d2b6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2b6f0);
}

// XP2 pending 0x2d2c8f0
void FillCivicSlot::Construct() {
    /* XP2 assembly
    0x2d2c8f0: push   rbx
    0x2d2c8f1: mov    rbx,rdi
    0x2d2c8f4: mov    esi,0x6331a2b6
    0x2d2c8f9: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2c8fe: mov    rax,QWORD PTR [rip+0xdde4d3]        # 3b0add8 <vtable for GameCore::Reporting::Notification::FillCivicSlot+0x15158>
    0x2d2c905: add    rax,0x10
    0x2d2c909: mov    QWORD PTR [rbx],rax
    0x2d2c90c: pop    rbx
    0x2d2c90d: ret
    */
    ::xp2::unimplemented(0x2d2c8f0);
}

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

// XP2 pending 0x2d2cb00
void FillCivicSlot::Destruct() {
    /* XP2 assembly
    0x2d2cb00: push   rbx
    0x2d2cb01: mov    rbx,rdi
    0x2d2cb04: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2cb09: mov    rdi,rbx
    0x2d2cb0c: pop    rbx
    0x2d2cb0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2cb00);
}

// XP2 pending 0x2d2cb20
void ForeignCityBecameFreeCity::Construct() {
    /* XP2 assembly
    0x2d2cb20: push   rbx
    0x2d2cb21: mov    rbx,rdi
    0x2d2cb24: mov    esi,0x1084acd
    0x2d2cb29: call   1f0d3c0 <GameCore::Reporting::Notification::Instance::Instance(GameCore::Notifications::Types)@plt>
    0x2d2cb2e: mov    rax,QWORD PTR [rip+0xde61d3]        # 3b12d08 <vtable for GameCore::Reporting::Notification::ForeignCityBecameFreeCity+0x1cfb8>
    0x2d2cb35: add    rax,0x10
    0x2d2cb39: mov    QWORD PTR [rbx],rax
    0x2d2cb3c: pop    rbx
    0x2d2cb3d: ret
    */
    ::xp2::unimplemented(0x2d2cb20);
}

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

// XP2 pending 0x2d2ccb0
void ForeignCityBecameFreeCity::Destruct() {
    /* XP2 assembly
    0x2d2ccb0: push   rbx
    0x2d2ccb1: mov    rbx,rdi
    0x2d2ccb4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2ccb9: mov    rdi,rbx
    0x2d2ccbc: pop    rbx
    0x2d2ccbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2ccb0);
}

} // namespace GameCore::Reporting::Notification
