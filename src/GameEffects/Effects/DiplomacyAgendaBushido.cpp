#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBushido.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23610c0
const char* DiplomacyAgendaBushido::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BUSHIDO"; }

// Linux XP2 RVA 0x23610d0
void DiplomacyAgendaBushido::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23610e0
bool DiplomacyAgendaBushido::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopMilitaryPercentage", 50 * 256)) * 0.01f;
    m_TopFaithCulturePercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopFaithCulturePercentage", 50 * 256)) * 0.01f;
    m_FollowsBushidoBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("FollowsBushidoBonus", 8 * 256));
    m_IgnoresBushidoPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("IgnoresBushidoPenalty", -6 * 256));
    return true;
}

// Linux XP2 RVA 0x2361270
bool DiplomacyAgendaBushido::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int military = object->GetStats()->GetMilitaryStrength(-1, true);
        const int strength = GetFaithCultureStrength(GameCore::PlayerTypes(object->GetID()));
        int count = 1, militaryRank = 1, strengthRank = 1;
        for (const int id : manager.GetAliveMajors()) {
            const auto* rival = manager.GetPlayer(id);
            if (rival->GetID() == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            if (rival->GetStats()->GetMilitaryStrength(-1, true) > military) ++militaryRank;
            if (GetFaithCultureStrength(GameCore::PlayerTypes(rival->GetID())) > strength) ++strengthRank;
        }
        if (m_TopMilitaryPercentage * count >= militaryRank) {
            const float cutoff = count * m_TopFaithCulturePercentage;
            if (cutoff >= strengthRank) value = m_FollowsBushidoBonus;
            else if (cutoff >= count + 1 - strengthRank) value = m_IgnoresBushidoPenalty;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2361440
int DiplomacyAgendaBushido::GetFaithCultureStrength(GameCore::PlayerTypes ePlayer) {
    const auto& game = *GetOwner()->game;
    const auto* player = game.GameGetPlayer(int(ePlayer));
    const auto& defs = game.grants->entry->build.yields.defs;
    const int faith = GameCore::FixedPoint::AsInt(player->GetYieldRate(defs.types.faith, defs));
    const int culture = GameCore::FixedPoint::AsInt(player->GetYieldRate(defs.types.culture, defs));
    return std::max(1, faith + culture);
}

// Linux XP2 RVA 0x23614b0
bool DiplomacyAgendaBushido::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x23614c0
bool DiplomacyAgendaBushido::SupportsRemove() const { return false; }

// XP2 pending 0x23614d0
void DiplomacyAgendaBushido::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23614d0: push   r14
    0x23614d2: push   rbx
    0x23614d3: sub    rsp,0x18
    0x23614d7: mov    rbx,rsi
    0x23614da: mov    r14,rdi
    0x23614dd: mov    rax,QWORD PTR [rcx]
    0x23614e0: mov    QWORD PTR [rsp+0x8],rax
    0x23614e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23614e9: mov    QWORD PTR [rsp+0x10],rax
    0x23614ee: test   rax,rax
    0x23614f1: je     23614fc
    0x23614f3: lock add QWORD PTR [rax+0x8],0x1
    0x23614fc: lea    rcx,[rsp+0x8]
    0x2361501: mov    rdi,r14
    0x2361504: mov    rsi,rbx
    0x2361507: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236150c: lea    rdi,[rsp+0x8]
    0x2361511: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361516: movss  xmm0,DWORD PTR [r14+0x78]
    0x236151c: mov    rdi,rbx
    0x236151f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361524: movss  xmm0,DWORD PTR [r14+0x7c]
    0x236152a: mov    rdi,rax
    0x236152d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361532: mov    esi,DWORD PTR [r14+0x80]
    0x2361539: mov    rdi,rax
    0x236153c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361541: mov    esi,DWORD PTR [r14+0x84]
    0x2361548: mov    rdi,rax
    0x236154b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361550: mov    rdi,rbx
    0x2361553: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361558: lea    esi,[rax-0x3]
    0x236155b: lea    rdx,[rip+0xb38859]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2361562: mov    rdi,rbx
    0x2361565: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236156a: mov    rdi,rbx
    0x236156d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361572: lea    esi,[rax-0x2]
    0x2361575: lea    rdx,[rip+0xb38852]        # 2e99dce <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x469e>
    0x236157c: mov    rdi,rbx
    0x236157f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361584: mov    rdi,rbx
    0x2361587: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236158c: lea    esi,[rax-0x1]
    0x236158f: lea    rdx,[rip+0xb387fb]        # 2e99d91 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4661>
    0x2361596: mov    rdi,rbx
    0x2361599: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236159e: mov    rdi,rbx
    0x23615a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23615a6: lea    rdx,[rip+0xb387f8]        # 2e99da5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4675>
    0x23615ad: mov    rdi,rbx
    0x23615b0: mov    esi,eax
    0x23615b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23615b7: add    rsp,0x18
    0x23615bb: pop    rbx
    0x23615bc: pop    r14
    0x23615be: ret
    0x23615bf: mov    rbx,rax
    0x23615c2: lea    rdi,[rsp+0x8]
    0x23615c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23615cc: mov    rdi,rbx
    0x23615cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23614d0);
}

// Linux XP2 RVA 0x2433d30
const char * DiplomacyAgendaBushido::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BUSHIDO";
}

} // namespace GameEffects::Effects
