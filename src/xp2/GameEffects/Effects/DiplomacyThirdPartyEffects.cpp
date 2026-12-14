#include "xp2/GameEffects/Effects/DiplomacyThirdPartyEffects.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2368240
const char * DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2368240: mov    eax,DWORD PTR [rdi+0x78]
    0x2368243: add    eax,0xffffffff
    0x2368246: cmp    eax,0x7
    0x2368249: ja     2368259
    0x236824b: cdqe
    0x236824d: lea    rcx,[rip+0x170780c]        # 3a6fa60 <typeinfo for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38>
    0x2368254: mov    rax,QWORD PTR [rcx+rax*8]
    0x2368258: ret
    0x2368259: xor    eax,eax
    0x236825b: ret
    */
    xp2::unimplemented(0x2368240);
}

// XP2 pending 0x2368260
const char * DiplomacyThirdPartyEffects::GetTypeName() {
    /* XP2 assembly
    0x2368260: lea    rax,[rip+0xb32aa6]        # 2e9ad0d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x55dd>
    0x2368267: ret
    */
    xp2::unimplemented(0x2368260);
}

// XP2 pending 0x2368270
void DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2368270: ret
    */
    xp2::unimplemented(0x2368270);
}

// XP2 pending 0x2369410
void DiplomacyThirdPartyEffects::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2369410: push   rbx
    0x2369411: sub    rsp,0x10
    0x2369415: mov    rax,QWORD PTR [rcx]
    0x2369418: mov    QWORD PTR [rsp],rax
    0x236941c: mov    rax,QWORD PTR [rcx+0x8]
    0x2369420: mov    QWORD PTR [rsp+0x8],rax
    0x2369425: test   rax,rax
    0x2369428: je     2369433
    0x236942a: lock add QWORD PTR [rax+0x8],0x1
    0x2369433: mov    rcx,rsp
    0x2369436: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236943b: mov    rdi,rsp
    0x236943e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2369443: add    rsp,0x10
    0x2369447: pop    rbx
    0x2369448: ret
    0x2369449: mov    rbx,rax
    0x236944c: mov    rdi,rsp
    0x236944f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2369454: mov    rdi,rbx
    0x2369457: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2369410);
}

// XP2 pending 0x2434240
DiplomacyThirdPartyEffects::~DiplomacyThirdPartyEffects() {
    /* XP2 assembly
    0x2434240: push   rbx
    0x2434241: mov    rbx,rdi
    0x2434244: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434249: mov    rdi,rbx
    0x243424c: pop    rbx
    0x243424d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434240);
}

} // namespace xp2::GameEffects::Effects
