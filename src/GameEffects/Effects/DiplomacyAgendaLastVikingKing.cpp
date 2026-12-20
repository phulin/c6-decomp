#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLastVikingKing.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362dd0
const char* DiplomacyAgendaLastVikingKing::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAST_VIKING_KING"; }

// Linux XP2 RVA 0x2362de0
void DiplomacyAgendaLastVikingKing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2362df0
bool DiplomacyAgendaLastVikingKing::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopMilitaryPercentage", 30 * 256)) * 0.01f;
    m_TopMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopMilitaryBonus", 8 * 256));
    m_EquivalentMilitaryPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("EquivalentMilitaryPercentage", 20 * 256)) * 0.01f;
    m_BetterMilitaryBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("BetterMilitaryBonus", 5 * 256));
    return true;
}

// Linux XP2 RVA 0x2362f80
bool DiplomacyAgendaLastVikingKing::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    constexpr int sea = 0;
    unsigned value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const auto& build = object->game->grants->entry->build;
        const auto coastal = [&](int index, int minimum) {
            const auto* plot = build.yields.map.GetPlot(index);
            return plot && build.game.IsCoastalLand(*plot, minimum);
        };
        if (object->GetStats()->GetNumOwnedCoastalLandTiles(build.yields, coastal) > 0) {
            const int ours = GetOwner()->GetStats()->GetMilitaryStrength(sea, true);
            if (!ours) return false;
            const int theirs = object->GetStats()->GetMilitaryStrength(sea, true);
            if (theirs > (1.0f + m_EquivalentMilitaryPercentage) * ours) value = m_BetterMilitaryBonus;
            else if (theirs < (1.0f - m_EquivalentMilitaryPercentage) * ours) value = 0u - m_BetterMilitaryBonus;
            int rank = 1, count = 1;
            for (const int id : manager.GetAliveMajors()) {
                if (id == object->GetID() || !manager.IsMajor(id)) continue;
                ++count;
                if (manager.GetPlayer(id)->GetStats()->GetMilitaryStrength(sea, true) > theirs) ++rank;
            }
            if (!theirs) rank = count;
            if (rank <= m_TopMilitaryPercentage * count) value += m_TopMilitaryBonus;
            else if (rank >= (1.0f - m_TopMilitaryPercentage) * count) value -= m_TopMilitaryBonus;
        }
    }
    SetModifierValue(static_cast<int>(value));
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23631b0
bool DiplomacyAgendaLastVikingKing::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x23631c0
bool DiplomacyAgendaLastVikingKing::SupportsRemove() const { return false; }

// XP2 pending 0x23631d0
void DiplomacyAgendaLastVikingKing::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23631d0: push   r14
    0x23631d2: push   rbx
    0x23631d3: sub    rsp,0x18
    0x23631d7: mov    rbx,rsi
    0x23631da: mov    r14,rdi
    0x23631dd: mov    rax,QWORD PTR [rcx]
    0x23631e0: mov    QWORD PTR [rsp+0x8],rax
    0x23631e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23631e9: mov    QWORD PTR [rsp+0x10],rax
    0x23631ee: test   rax,rax
    0x23631f1: je     23631fc
    0x23631f3: lock add QWORD PTR [rax+0x8],0x1
    0x23631fc: lea    rcx,[rsp+0x8]
    0x2363201: mov    rdi,r14
    0x2363204: mov    rsi,rbx
    0x2363207: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236320c: lea    rdi,[rsp+0x8]
    0x2363211: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363216: movss  xmm0,DWORD PTR [r14+0x78]
    0x236321c: mov    rdi,rbx
    0x236321f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2363224: movss  xmm0,DWORD PTR [r14+0x7c]
    0x236322a: mov    rdi,rax
    0x236322d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2363232: mov    esi,DWORD PTR [r14+0x80]
    0x2363239: mov    rdi,rax
    0x236323c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2363241: mov    esi,DWORD PTR [r14+0x84]
    0x2363248: mov    rdi,rax
    0x236324b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2363250: mov    rdi,rbx
    0x2363253: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2363258: lea    esi,[rax-0x3]
    0x236325b: lea    rdx,[rip+0xb36b59]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2363262: mov    rdi,rbx
    0x2363265: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236326a: mov    rdi,rbx
    0x236326d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2363272: lea    esi,[rax-0x2]
    0x2363275: lea    rdx,[rip+0xb36f79]        # 2e9a1f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ac5>
    0x236327c: mov    rdi,rbx
    0x236327f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2363284: mov    rdi,rbx
    0x2363287: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236328c: lea    esi,[rax-0x1]
    0x236328f: lea    rdx,[rip+0xb36f1d]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x2363296: mov    rdi,rbx
    0x2363299: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236329e: mov    rdi,rbx
    0x23632a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23632a6: lea    rdx,[rip+0xb36f34]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x23632ad: mov    rdi,rbx
    0x23632b0: mov    esi,eax
    0x23632b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23632b7: add    rsp,0x18
    0x23632bb: pop    rbx
    0x23632bc: pop    r14
    0x23632be: ret
    0x23632bf: mov    rbx,rax
    0x23632c2: lea    rdi,[rsp+0x8]
    0x23632c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23632cc: mov    rdi,rbx
    0x23632cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23631d0);
}

// Linux XP2 RVA 0x2433e30
const char * DiplomacyAgendaLastVikingKing::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAST_VIKING_KING";
}

} // namespace GameEffects::Effects
