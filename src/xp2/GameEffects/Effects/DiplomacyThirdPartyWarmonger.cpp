#include "xp2/GameEffects/Effects/DiplomacyThirdPartyWarmonger.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dc460
const char * DiplomacyThirdPartyWarmonger::GetTypeName() {
    /* XP2 assembly
    0x23dc460: lea    rax,[rip+0xac7fe2]        # 2ea4449 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed19>
    0x23dc467: ret
    */
    xp2::unimplemented(0x23dc460);
}

// XP2 pending 0x23dc470
void DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc470: ret
    */
    xp2::unimplemented(0x23dc470);
}

// XP2 pending 0x23dc6c0
void DiplomacyThirdPartyWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc6c0: push   rbx
    0x23dc6c1: sub    rsp,0x10
    0x23dc6c5: mov    rax,QWORD PTR [rcx]
    0x23dc6c8: mov    QWORD PTR [rsp],rax
    0x23dc6cc: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc6d0: mov    QWORD PTR [rsp+0x8],rax
    0x23dc6d5: test   rax,rax
    0x23dc6d8: je     23dc6e3
    0x23dc6da: lock add QWORD PTR [rax+0x8],0x1
    0x23dc6e3: mov    rcx,rsp
    0x23dc6e6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc6eb: mov    rdi,rsp
    0x23dc6ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc6f3: add    rsp,0x10
    0x23dc6f7: pop    rbx
    0x23dc6f8: ret
    0x23dc6f9: mov    rbx,rax
    0x23dc6fc: mov    rdi,rsp
    0x23dc6ff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc704: mov    rdi,rbx
    0x23dc707: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23dc6c0);
}

// XP2 pending 0x2438ab0
DiplomacyThirdPartyWarmonger::~DiplomacyThirdPartyWarmonger() {
    /* XP2 assembly
    0x2438ab0: push   rbx
    0x2438ab1: mov    rbx,rdi
    0x2438ab4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438ab9: mov    rdi,rbx
    0x2438abc: pop    rbx
    0x2438abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438ab0);
}

// XP2 pending 0x2438ad0
const char * DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438ad0: lea    rax,[rip+0xa6d3cc]        # 2ea5ea3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10773>
    0x2438ad7: ret
    */
    xp2::unimplemented(0x2438ad0);
}

} // namespace xp2::GameEffects::Effects
