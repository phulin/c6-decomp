#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23669e0
const char* DiplomacyConvertCity::GetTypeName() { return "EFFECT_DIPLOMACY_CONVERT_CITY"; }

// Linux XP2 RVA 0x23669f0
void DiplomacyConvertCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2366a00
bool DiplomacyConvertCity::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    m_ConversionPenalty = unsigned(args.GetNumericValue("ConversionPenalty", 2 * 256) >> 8);
    return true;
}

// Linux XP2 RVA 0x2366a90
bool DiplomacyConvertCity::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const auto* trade = Context().relations.trade;
    if (!trade) return false;
    const int first = GetOwner()->GetID();
    const bool connected = Simulation::Diplomacy::CountOutgoingRoutesTo(*trade, first, other) > 0 ||
                           Simulation::Diplomacy::CountOutgoingRoutesTo(*trade, other, first) > 0;
    SetModifierValue(connected ? int(m_ConversionPenalty) : 0);
    GameEffects::Effects::DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x2366b40
bool DiplomacyConvertCity::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x2366b50
bool DiplomacyConvertCity::SupportsRemove() const {
    return false;
}

// XP2 pending 0x2366b60
void DiplomacyConvertCity::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366b60: push   r14
    0x2366b62: push   rbx
    0x2366b63: sub    rsp,0x18
    0x2366b67: mov    rbx,rsi
    0x2366b6a: mov    r14,rdi
    0x2366b6d: mov    rax,QWORD PTR [rcx]
    0x2366b70: mov    QWORD PTR [rsp+0x8],rax
    0x2366b75: mov    rax,QWORD PTR [rcx+0x8]
    0x2366b79: mov    QWORD PTR [rsp+0x10],rax
    0x2366b7e: test   rax,rax
    0x2366b81: je     2366b8c
    0x2366b83: lock add QWORD PTR [rax+0x8],0x1
    0x2366b8c: lea    rcx,[rsp+0x8]
    0x2366b91: mov    rdi,r14
    0x2366b94: mov    rsi,rbx
    0x2366b97: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2366b9c: lea    rdi,[rsp+0x8]
    0x2366ba1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366ba6: mov    esi,DWORD PTR [r14+0x78]
    0x2366baa: mov    rdi,rbx
    0x2366bad: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2366bb2: mov    rdi,rbx
    0x2366bb5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2366bba: lea    rdx,[rip+0xb33d1c]        # 2e9a8dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51ad>
    0x2366bc1: mov    rdi,rbx
    0x2366bc4: mov    esi,eax
    0x2366bc6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2366bcb: add    rsp,0x18
    0x2366bcf: pop    rbx
    0x2366bd0: pop    r14
    0x2366bd2: ret
    0x2366bd3: mov    rbx,rax
    0x2366bd6: lea    rdi,[rsp+0x8]
    0x2366bdb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366be0: mov    rdi,rbx
    0x2366be3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2366b60);
}

// Linux XP2 RVA 0x24340a0
DiplomacyConvertCity::~DiplomacyConvertCity() = default;

// Linux XP2 RVA 0x24340c0
const char* DiplomacyConvertCity::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CONVERT_CITY";
}

// Linux XP2 RVA 0x24dcb10
DiplomacyConvertCity::DiplomacyConvertCity() = default;

} // namespace GameEffects::Effects
