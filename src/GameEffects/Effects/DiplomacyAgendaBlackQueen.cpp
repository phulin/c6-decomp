#include "GameEffects/Effects/DiplomacyAgendaBlackQueen.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360bb0
const char* DiplomacyAgendaBlackQueen::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BLACK_QUEEN"; }

// Linux XP2 RVA 0x2360bc0
void DiplomacyAgendaBlackQueen::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2360bd0
bool DiplomacyAgendaBlackQueen::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopEspionagePercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopEspionagePercentage", 25 * 256)) * 0.01f;
    m_TopEspionageBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopEspionageBonus", 8 * 256));
    m_SpyStrengthMultiplier = GameCore::FixedPoint::AsInt(args.GetNumericValue("SpyStrengthMultiplier", 10 * 256));
    return true;
}

// Linux XP2 RVA 0x2360d00
bool DiplomacyAgendaBlackQueen::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int strength = GetEspionageStrength(GameCore::PlayerTypes(object->GetID()));
        int count = 1, rank = 1, ties = 0;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            if (GetEspionageStrength(GameCore::PlayerTypes(id)) > strength) ++rank;
            else if (GetEspionageStrength(GameCore::PlayerTypes(id)) == strength) ++ties;
        }
        if (rank + ties <= m_TopEspionagePercentage * count) value = int(m_TopEspionageBonus);
        else if (rank >= (1.f - m_TopEspionagePercentage) * count) value = int(0u - m_TopEspionageBonus);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2360ed0
int DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes ePlayer) {
    const auto& manager = GetOwner()->game->GetPlayerManager();
    const auto* player = manager.GetPlayer(int(ePlayer));
    const auto spy = GameCore::Types::GetIndex(GameCore::UnitTypes(GameCore::Utilities::MakeHash("UNIT_SPY")));
    const auto count = player->GetUnits()->GetNumUnitsOfType(int(spy));
    unsigned visibility = 0;
    for (const int id : manager.GetAliveMajors())
        if (id != int(ePlayer) && manager.IsMajor(id))
            visibility += player->GetDiplomacy()->GetVisibilityOn(id);
    return int(visibility + unsigned(count) * m_SpyStrengthMultiplier);
}

// Linux XP2 RVA 0x2360fc0
bool DiplomacyAgendaBlackQueen::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2360fd0
bool DiplomacyAgendaBlackQueen::SupportsRemove() const { return false; }

// XP2 pending 0x2360fe0
void DiplomacyAgendaBlackQueen::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360fe0: push   r14
    0x2360fe2: push   rbx
    0x2360fe3: sub    rsp,0x18
    0x2360fe7: mov    rbx,rsi
    0x2360fea: mov    r14,rdi
    0x2360fed: mov    rax,QWORD PTR [rcx]
    0x2360ff0: mov    QWORD PTR [rsp+0x8],rax
    0x2360ff5: mov    rax,QWORD PTR [rcx+0x8]
    0x2360ff9: mov    QWORD PTR [rsp+0x10],rax
    0x2360ffe: test   rax,rax
    0x2361001: je     236100c
    0x2361003: lock add QWORD PTR [rax+0x8],0x1
    0x236100c: lea    rcx,[rsp+0x8]
    0x2361011: mov    rdi,r14
    0x2361014: mov    rsi,rbx
    0x2361017: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236101c: lea    rdi,[rsp+0x8]
    0x2361021: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361026: movss  xmm0,DWORD PTR [r14+0x78]
    0x236102c: mov    rdi,rbx
    0x236102f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361034: mov    esi,DWORD PTR [r14+0x7c]
    0x2361038: mov    rdi,rax
    0x236103b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361040: mov    esi,DWORD PTR [r14+0x80]
    0x2361047: mov    rdi,rax
    0x236104a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236104f: mov    rdi,rbx
    0x2361052: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361057: lea    esi,[rax-0x2]
    0x236105a: lea    rdx,[rip+0xb38ccc]        # 2e99d2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45fd>
    0x2361061: mov    rdi,rbx
    0x2361064: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361069: mov    rdi,rbx
    0x236106c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361071: lea    esi,[rax-0x1]
    0x2361074: lea    rdx,[rip+0xb38c8a]        # 2e99d05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45d5>
    0x236107b: mov    rdi,rbx
    0x236107e: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361083: mov    rdi,rbx
    0x2361086: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236108b: lea    rdx,[rip+0xb38c85]        # 2e99d17 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45e7>
    0x2361092: mov    rdi,rbx
    0x2361095: mov    esi,eax
    0x2361097: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236109c: add    rsp,0x18
    0x23610a0: pop    rbx
    0x23610a1: pop    r14
    0x23610a3: ret
    0x23610a4: mov    rbx,rax
    0x23610a7: lea    rdi,[rsp+0x8]
    0x23610ac: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23610b1: mov    rdi,rbx
    0x23610b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2360fe0);
}

// Linux XP2 RVA 0x2433d00
const char * DiplomacyAgendaBlackQueen::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BLACK_QUEEN";
}

} // namespace GameEffects::Effects
