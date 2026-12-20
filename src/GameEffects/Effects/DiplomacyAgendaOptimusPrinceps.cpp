#include "GameEffects/Effects/DiplomacyAgendaOptimusPrinceps.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2363ce0
const char* DiplomacyAgendaOptimusPrinceps::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPTIMUS_PRINCEPS"; }

// Linux XP2 RVA 0x2363cf0
void DiplomacyAgendaOptimusPrinceps::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2363d00
bool DiplomacyAgendaOptimusPrinceps::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopTerritoryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopTerritoryPercentage", 25 * 256)) * 0.01f;
    m_TopTerritoryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopTerritoryBonus", 8 * 256));
    m_EquivalentTerritoryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("EquivalentTerritoryPercentage", 20 * 256)) * 0.01f;
    m_BetterTerritoryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("BetterTerritoryBonus", 5 * 256));
    return true;
}

// Linux XP2 RVA 0x2363e90
bool DiplomacyAgendaOptimusPrinceps::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const auto& map = object->game->GetMap()->GetImprovementBuilder().yields;
        const int owner = GetOwner()->GetStats()->GetNumOwnedTiles(map);
        const int subject = object->GetStats()->GetNumOwnedTiles(map);
        unsigned bonus = 0;
        if (subject > (1.f + m_EquivalentTerritoryPercentage) * owner) bonus = m_BetterTerritoryBonus;
        else if (subject < (1.f - m_EquivalentTerritoryPercentage) * owner) bonus = 0u - m_BetterTerritoryBonus;
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += manager.GetPlayer(id)->GetStats()->GetNumOwnedTiles(map) > subject;
        }
        if (rank <= m_TopTerritoryPercentage * count) bonus += m_TopTerritoryBonus;
        else if (rank >= (1.f - m_TopTerritoryPercentage) * count) bonus -= m_TopTerritoryBonus;
        value = int(bonus);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2364070
bool DiplomacyAgendaOptimusPrinceps::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2364080
bool DiplomacyAgendaOptimusPrinceps::SupportsRemove() const { return false; }

// XP2 pending 0x2364090
void DiplomacyAgendaOptimusPrinceps::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364090: push   r14
    0x2364092: push   rbx
    0x2364093: sub    rsp,0x18
    0x2364097: mov    rbx,rsi
    0x236409a: mov    r14,rdi
    0x236409d: mov    rax,QWORD PTR [rcx]
    0x23640a0: mov    QWORD PTR [rsp+0x8],rax
    0x23640a5: mov    rax,QWORD PTR [rcx+0x8]
    0x23640a9: mov    QWORD PTR [rsp+0x10],rax
    0x23640ae: test   rax,rax
    0x23640b1: je     23640bc
    0x23640b3: lock add QWORD PTR [rax+0x8],0x1
    0x23640bc: lea    rcx,[rsp+0x8]
    0x23640c1: mov    rdi,r14
    0x23640c4: mov    rsi,rbx
    0x23640c7: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23640cc: lea    rdi,[rsp+0x8]
    0x23640d1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23640d6: movss  xmm0,DWORD PTR [r14+0x78]
    0x23640dc: mov    rdi,rbx
    0x23640df: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x23640e4: movss  xmm0,DWORD PTR [r14+0x7c]
    0x23640ea: mov    rdi,rax
    0x23640ed: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x23640f2: mov    esi,DWORD PTR [r14+0x80]
    0x23640f9: mov    rdi,rax
    0x23640fc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364101: mov    esi,DWORD PTR [r14+0x84]
    0x2364108: mov    rdi,rax
    0x236410b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364110: mov    rdi,rbx
    0x2364113: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364118: lea    esi,[rax-0x3]
    0x236411b: lea    rdx,[rip+0xb36362]        # 2e9a484 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d54>
    0x2364122: mov    rdi,rbx
    0x2364125: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236412a: mov    rdi,rbx
    0x236412d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364132: lea    esi,[rax-0x2]
    0x2364135: lea    rdx,[rip+0xb3635c]        # 2e9a498 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d68>
    0x236413c: mov    rdi,rbx
    0x236413f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364144: mov    rdi,rbx
    0x2364147: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236414c: lea    esi,[rax-0x1]
    0x236414f: lea    rdx,[rip+0xb362e9]        # 2e9a43f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d0f>
    0x2364156: mov    rdi,rbx
    0x2364159: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236415e: mov    rdi,rbx
    0x2364161: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364166: lea    rdx,[rip+0xb36302]        # 2e9a46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d3f>
    0x236416d: mov    rdi,rbx
    0x2364170: mov    esi,eax
    0x2364172: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364177: add    rsp,0x18
    0x236417b: pop    rbx
    0x236417c: pop    r14
    0x236417e: ret
    0x236417f: mov    rbx,rax
    0x2364182: lea    rdi,[rsp+0x8]
    0x2364187: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x236418c: mov    rdi,rbx
    0x236418f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2364090);
}

// Linux XP2 RVA 0x2433f10
const char * DiplomacyAgendaOptimusPrinceps::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_OPTIMUS_PRINCEPS";
}

} // namespace GameEffects::Effects
