#include "GameEffects/Effects/DiplomacyAgendaAyyubidDynasty.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360750
const char* DiplomacyAgendaAyyubidDynasty::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_AYYUBID_DYNASTY"; }

// Linux XP2 RVA 0x2360760
void DiplomacyAgendaAyyubidDynasty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2360770
bool DiplomacyAgendaAyyubidDynasty::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HasBuildingBonus = GameCore::FixedPoint::AsInt(args.GetNumericValue("HasBuildingBonus", 8 * 256));
    m_StartedOtherReligionPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("StartedOtherReligionPenalty", -4 * 256));
    m_FightingOurReligionPenalty = GameCore::FixedPoint::AsInt(args.GetNumericValue("FightingOurReligionPenalty", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x2360890
bool DiplomacyAgendaAyyubidDynasty::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID())) {
        const auto& game = GetOwner()->active_upkeep()->faith.value().game;
        const auto religion = GetOwner()->GetReligion()->GetReligionTypeCreated(game);
        if (religion != -1) {
            const auto player = GameCore::PlayerTypes(object->GetID());
            if (object->GetReligion()->HasCreatedReligion(game)) {
                value = m_StartedOtherReligionPenalty;
                if (AtWarWithOurReligion(player, GameCore::ReligionTypes(religion)))
                    value = int(unsigned(value) + m_FightingOurReligionPenalty);
            } else {
                const auto building = GetOwner()->GetReligion()->GetWorshipBuilding(game);
                if (building != -1 && HasOurReligiousBuilding(player, GameCore::BuildingTypes(building)))
                    value = m_HasBuildingBonus;
            }
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2360970
bool DiplomacyAgendaAyyubidDynasty::AtWarWithOurReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion) {
    const auto& manager = GetOwner()->game->GetPlayerManager();
    const auto& game = GetOwner()->active_upkeep()->faith.value().game;
    const Simulation::Requirements::RelationQueries queries{
        Context().relations, Context().turn, manager.GetAliveMajors(),
        [&](int id) { return manager.turn_state(id).IsAlive(); }};
    for (const int id : manager.GetAliveMajors()) {
        if (queries.IsAtWarWith(int(ePlayer), id) &&
            manager.GetPlayer(id)->GetReligion()->GetReligionInMajorityOfCities(game) == int(eReligion))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2360a00
bool DiplomacyAgendaAyyubidDynasty::HasOurReligiousBuilding(GameCore::PlayerTypes ePlayer, GameCore::BuildingTypes eBuilding) {
    const auto& cities = *GetOwner()->game->GetPlayerManager().GetPlayer(int(ePlayer))->GetCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city)
        if (city->second.GetBuildings().HasBuilding(int(eBuilding))) return true;
    return false;
}

// Linux XP2 RVA 0x2360ab0
bool DiplomacyAgendaAyyubidDynasty::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2360ac0
bool DiplomacyAgendaAyyubidDynasty::SupportsRemove() const { return false; }

// XP2 pending 0x2360ad0
void DiplomacyAgendaAyyubidDynasty::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360ad0: push   r14
    0x2360ad2: push   rbx
    0x2360ad3: sub    rsp,0x18
    0x2360ad7: mov    rbx,rsi
    0x2360ada: mov    r14,rdi
    0x2360add: mov    rax,QWORD PTR [rcx]
    0x2360ae0: mov    QWORD PTR [rsp+0x8],rax
    0x2360ae5: mov    rax,QWORD PTR [rcx+0x8]
    0x2360ae9: mov    QWORD PTR [rsp+0x10],rax
    0x2360aee: test   rax,rax
    0x2360af1: je     2360afc
    0x2360af3: lock add QWORD PTR [rax+0x8],0x1
    0x2360afc: lea    rcx,[rsp+0x8]
    0x2360b01: mov    rdi,r14
    0x2360b04: mov    rsi,rbx
    0x2360b07: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2360b0c: lea    rdi,[rsp+0x8]
    0x2360b11: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360b16: mov    esi,DWORD PTR [r14+0x78]
    0x2360b1a: mov    rdi,rbx
    0x2360b1d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b22: mov    esi,DWORD PTR [r14+0x7c]
    0x2360b26: mov    rdi,rax
    0x2360b29: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b2e: mov    esi,DWORD PTR [r14+0x80]
    0x2360b35: mov    rdi,rax
    0x2360b38: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2360b3d: mov    rdi,rbx
    0x2360b40: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b45: lea    esi,[rax-0x2]
    0x2360b48: lea    rdx,[rip+0xb39133]        # 2e99c82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4552>
    0x2360b4f: mov    rdi,rbx
    0x2360b52: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b57: mov    rdi,rbx
    0x2360b5a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b5f: lea    esi,[rax-0x1]
    0x2360b62: lea    rdx,[rip+0xb3912a]        # 2e99c93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4563>
    0x2360b69: mov    rdi,rbx
    0x2360b6c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b71: mov    rdi,rbx
    0x2360b74: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2360b79: lea    rdx,[rip+0xb3912f]        # 2e99caf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x457f>
    0x2360b80: mov    rdi,rbx
    0x2360b83: mov    esi,eax
    0x2360b85: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2360b8a: add    rsp,0x18
    0x2360b8e: pop    rbx
    0x2360b8f: pop    r14
    0x2360b91: ret
    0x2360b92: mov    rbx,rax
    0x2360b95: lea    rdi,[rsp+0x8]
    0x2360b9a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2360b9f: mov    rdi,rbx
    0x2360ba2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2360ad0);
}

// Linux XP2 RVA 0x2433cd0
const char * DiplomacyAgendaAyyubidDynasty::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AYYUBID_DYNASTY";
}

} // namespace GameEffects::Effects
