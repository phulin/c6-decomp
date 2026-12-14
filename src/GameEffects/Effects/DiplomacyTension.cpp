#include "GameEffects/Effects/DiplomacyTension.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc350
const char* DiplomacyTension::GetTypeName() { return "EFFECT_DIPLOMACY_TENSION"; }

// Linux XP2 RVA 0x23dc360
void DiplomacyTension::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dc370
bool DiplomacyTension::Apply(int other, int id) {
    SetModifierValue(context->relations.GetTensionScore(GetOwner().player, other));
    DiplomacySimpleEffect::Apply(other, id);
    Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc3f0
bool DiplomacyTension::Remove(int other, int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc400
bool DiplomacyTension::SupportsRemove() const {
    return false;
}

// XP2 pending 0x23dc410
void DiplomacyTension::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc410: push   rbx
    0x23dc411: sub    rsp,0x10
    0x23dc415: mov    rax,QWORD PTR [rcx]
    0x23dc418: mov    QWORD PTR [rsp],rax
    0x23dc41c: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc420: mov    QWORD PTR [rsp+0x8],rax
    0x23dc425: test   rax,rax
    0x23dc428: je     23dc433
    0x23dc42a: lock add QWORD PTR [rax+0x8],0x1
    0x23dc433: mov    rcx,rsp
    0x23dc436: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc43b: mov    rdi,rsp
    0x23dc43e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc443: add    rsp,0x10
    0x23dc447: pop    rbx
    0x23dc448: ret
    0x23dc449: mov    rbx,rax
    0x23dc44c: mov    rdi,rsp
    0x23dc44f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc454: mov    rdi,rbx
    0x23dc457: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23dc410);
}

// Linux XP2 RVA 0x2438a80
DiplomacyTension::~DiplomacyTension() = default;

// XP2 pending 0x2438aa0
const char * DiplomacyTension::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438aa0: lea    rax,[rip+0xa6d3d7]        # 2ea5e7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1074e>
    0x2438aa7: ret
    */
    xp2::unimplemented(0x2438aa0);
}

// Linux XP2 RVA 0x261c9e0
DiplomacyTension::DiplomacyTension() = default;

} // namespace GameEffects::Effects
