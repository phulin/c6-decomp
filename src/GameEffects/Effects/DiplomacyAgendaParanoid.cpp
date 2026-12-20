#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23641a0
const char* DiplomacyAgendaParanoid::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PARANOID"; }

// Linux XP2 RVA 0x23641b0
void DiplomacyAgendaParanoid::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23641c0
bool DiplomacyAgendaParanoid::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_DominantMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("DominantMilitaryPercentage", 50 * 256)) * 0.01f;
    m_NearbyCityRange = GameCore::FixedPoint::AsInt(args.GetNumericValue("NearbyCityRange", 6 * 256));
    m_ParanoiaModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("ParanoiaModifier", -6 * 256));
    m_NoThreatModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("NoThreatModifier", 8 * 256));
    return true;
}

// Linux XP2 RVA 0x2364340
bool DiplomacyAgendaParanoid::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID())) {
        const auto* map = GameCore::Context::Globals::GetMap();
        const float ours = GetOwner()->GetStats()->GetMilitaryStrength(-1, true);
        const float theirs = object->GetStats()->GetMilitaryStrength(-1, true);
        const float factor = 1.f + m_DominantMilitaryPercentage;
        if (theirs > factor * ours) value = int(m_ParanoiaModifier);
        else if (factor * theirs > ours) value = int(m_NoThreatModifier);
        else {
            const auto& home = *GetOwner()->GetCities();
            const auto& away = *object->GetCities();
            for (auto a = home.Begin(); a != home.End() && !value; ++a) {
                for (auto b = away.Begin(); b != away.End(); ++b) {
                    if (map->GetPlotDistance(a->second.GetLocation(), b->second.GetLocation()) <= int(m_NearbyCityRange)) {
                        value = int(m_ParanoiaModifier);
                        break;
                    }
                }
            }
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23645b0
bool DiplomacyAgendaParanoid::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x23645c0
bool DiplomacyAgendaParanoid::SupportsRemove() const { return false; }

// XP2 pending 0x23645d0
void DiplomacyAgendaParanoid::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23645d0: push   r14
    0x23645d2: push   rbx
    0x23645d3: sub    rsp,0x18
    0x23645d7: mov    rbx,rsi
    0x23645da: mov    r14,rdi
    0x23645dd: mov    rax,QWORD PTR [rcx]
    0x23645e0: mov    QWORD PTR [rsp+0x8],rax
    0x23645e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23645e9: mov    QWORD PTR [rsp+0x10],rax
    0x23645ee: test   rax,rax
    0x23645f1: je     23645fc
    0x23645f3: lock add QWORD PTR [rax+0x8],0x1
    0x23645fc: lea    rcx,[rsp+0x8]
    0x2364601: mov    rdi,r14
    0x2364604: mov    rsi,rbx
    0x2364607: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236460c: lea    rdi,[rsp+0x8]
    0x2364611: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364616: movss  xmm0,DWORD PTR [r14+0x78]
    0x236461c: mov    rdi,rbx
    0x236461f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364624: mov    esi,DWORD PTR [r14+0x7c]
    0x2364628: mov    rdi,rax
    0x236462b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364630: mov    esi,DWORD PTR [r14+0x80]
    0x2364637: mov    rdi,rax
    0x236463a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236463f: mov    esi,DWORD PTR [r14+0x84]
    0x2364646: mov    rdi,rax
    0x2364649: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236464e: mov    rdi,rbx
    0x2364651: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364656: lea    esi,[rax-0x3]
    0x2364659: lea    rdx,[rip+0xb35e74]        # 2e9a4d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4da4>
    0x2364660: mov    rdi,rbx
    0x2364663: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364668: mov    rdi,rbx
    0x236466b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364670: lea    esi,[rax-0x2]
    0x2364673: lea    rdx,[rip+0xb35e75]        # 2e9a4ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dbf>
    0x236467a: mov    rdi,rbx
    0x236467d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364682: mov    rdi,rbx
    0x2364685: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236468a: lea    esi,[rax-0x1]
    0x236468d: lea    rdx,[rip+0xb35e6b]        # 2e9a4ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4dcf>
    0x2364694: mov    rdi,rbx
    0x2364697: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236469c: mov    rdi,rbx
    0x236469f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23646a4: lea    rdx,[rip+0xb35e65]        # 2e9a510 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4de0>
    0x23646ab: mov    rdi,rbx
    0x23646ae: mov    esi,eax
    0x23646b0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23646b5: add    rsp,0x18
    0x23646b9: pop    rbx
    0x23646ba: pop    r14
    0x23646bc: ret
    0x23646bd: mov    rbx,rax
    0x23646c0: lea    rdi,[rsp+0x8]
    0x23646c5: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23646ca: mov    rdi,rbx
    0x23646cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23645d0);
}

// Linux XP2 RVA 0x2433f40
const char * DiplomacyAgendaParanoid::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PARANOID";
}

} // namespace GameEffects::Effects
