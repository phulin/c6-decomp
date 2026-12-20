#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Serialization/MessageStream.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Serialization/GameStream.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/AI/Operation/Relations.hpp"
#include "RecycledIDContainer.hpp"
#include "String/Basic.hpp"
#include <algorithm>

namespace GameCore::AI::Operation {

namespace {
// XP2 resolves these globals at 0x1fc924d and following, using the active target table.
bool matchesTarget(const Operation& op, AiTargetType type, const char* name) {
    if (int(type) < 0) return false;
    const auto key = AiTargetType(GameCore::Utilities::MakeHash(name));
    if (auto* targets = op.m_player->external_targets; targets && targets->targetTypes)
        return type == Types::GetTypeIndexT(*targets->targetTypes, key);
    if (Context::Globals::GetContext()) return type == Types::GetIndex(key);
    throw std::logic_error("operation requires target definitions");
}

void resolveDistrict(Operation& op, const Simulation::PlotCoord& location, const Map::Instance* map) {
    if (!matchesTarget(op, op.GetTargetType(), "TARGET_ENEMY_COMBAT_DISTRICT") &&
        !matchesTarget(op, op.GetTargetType(), "TARGET_ENEMY_PASSIVE_DISTRICT")) return;
    if (map) {
        const auto* plot = map->grid.GetPlot(location);
        if (!plot) throw std::logic_error("invalid operation district target");
        op.editTarget().TargetId = map->GetImprovementBuilder().game.plots.at(plot->index).GetDistrict();
        return;
    }
    const auto index = op.m_player->game->map->GetPlotIndex(location);
    op.editTarget().TargetId = op.m_player->roster->player.world.cities.plots.at(index).GetDistrict();
}

bool canDamageDistrict(const Operation& operation, const Simulation::DistrictWork& district,
                       const City::Instance& city, const CivKnowledge& knowledge) {
    using Simulation::RangedOperations::Slot;
    using Unit::Operations::RangeAttack;
    const auto& player = *operation.GetOwner();
    const auto& game = *player.game;
    const auto* parameters = knowledge.parameters ? knowledge.parameters : Context::Globals::GetParameters();
    if (!parameters) throw std::logic_error("missing operation combat parameters");
    const int heal = parameters->COMBAT_HEAL_CITY_GARRISON();
    Combat::Results results;
    const Combat::Manager* combat = nullptr;
    bool urban = false;
    int hits = 0, damage = 0, defense = 0;
    for (const auto& team : operation) {
        for (auto id : team) {
            const auto& roster = *player.GetUnits();
            const auto* unit = roster.units.Slots().Find(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;

            // The registered attack handler borrows the live combat world. Bind
            // its defender once, on the first member that needs a preview.
            if (!combat) {
                const auto* registry = game.operations;
                if (!registry && game.components)
                    registry = Simulation::UnitOperations::Registry::Get(*game.components);
                const auto* attack = registry ? dynamic_cast<const RangeAttack*>(
                    registry->GetHandlerFromHash(RangeAttack::GetOperationHash())) : nullptr;
                if (!attack) throw std::logic_error("missing operation combat world");
                combat = &attack->world;
            }
            auto& actor = combat->actor(roster.movement.units.at(unit->GetID()));
            if (!results.GetDistrict(Slot::defender)) {
                const auto& placement = combat->placement(actor);
                const auto& site = placement.plot(district.GetLocation(*game.map)).district;
                if (!site) throw std::logic_error("missing operation combat district");
                auto& defender = combat->district(*site);
                results.SetDistrict(Slot::defender, &defender);
                const int owner = site->owner;
                if (owner != -1 && game.IsFreeCities(owner)) {
                    const auto* free = game.components ? FreeCities::Manager::Get(*game.components) : combat->free_cities;
                    if (site->defensible && free) {
                        if (const auto* record = free->GetFreeCityAt(city.GetLocation()))
                            urban = record->GetUrbanDefenses() > 0;
                    }
                } else if (owner != -1) {
                    const auto walls = combat->wall_effects.find(owner);
                    if (walls != combat->wall_effects.end() && walls->second.buildings)
                        urban = walls->second.buildings->GetCityUrbanDefenses() > 0;
                }
            }
            if (!urban && (actor.IsBypassWalls() || actor.IsEnableWallAttack() ||
                           actor.HasAnyBypassWallsPromotionClass() || actor.HasAnyEnableWallAttackPromotionClass()))
                return true;

            results.SetUnit(Slot::attacker, &actor);
            Combat::Manager::SetCombatTypeFromMembers(&results);
            combat->AddSupportMembers(&results, 0x40);
            combat->GenerateCombatResults(results, nullptr, true);
            const int hit = results.GetDamageTo(Slot::defender);
            const int wall = results.GetDefenseDamageTo(Slot::defender);
            if (hit >= heal || wall >= heal) return true;
            damage = int(unsigned(damage) + unsigned(hit));
            defense = int(unsigned(defense) + unsigned(wall));
            if (hit >= (heal >> 1) || wall >= (heal >> 1)) {
                if (++hits == 2) return true;
            } else if (damage > heal || defense > int(unsigned(heal) * 2)) {
                return true;
            }
        }
    }
    return false;
}
} // namespace

// Linux XP2 RVA 0x1fccea0
unsigned Operation::GetTreeControlId() const {
    return m_treeControlId.m_value;
}

// Linux XP2 RVA 0x1fcceb0
unsigned Operation::GetTreeManagerId() const {
    return m_treeManagerId.m_value;
}

// Linux XP2 RVA 0x206dfc0
const Simulation::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.m_value.Location;
}

// Linux XP2 RVA 0x208e9c0
const GameCore::PlayerTypes Operation::GetEnemyPlayer() const {
    return m_target.m_value.Enemy;
}

// Linux XP2 RVA 0x208e9d0
const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.m_value.TargetType;
}

// Linux XP2 RVA 0x214ee50
int Operation::GetCombatStrength() const {
    return m_opStrength.m_value;
}

// Linux XP2 RVA 0x214ee60
void Operation::SetIsEmergency(bool emergency) {
    m_isEmergency.edit() = emergency;
}

// Linux XP2 RVA 0x214eef0
unsigned Operation::GetControlId() const {
    return m_controlId.m_value;
}

// Linux XP2 RVA 0x214ef60
const GameCore::AI::Operation::OperationDef & Operation::GetOpDef() const {
    return m_opDefinition.m_value;
}

// Linux XP2 RVA 0x214f330
bool Operation::IsWarReady() const {
    return m_warReady.m_value;
}

// Linux XP2 RVA 0x214f340
Operation::const_iterator Operation::begin() const {
    return m_teams.m_value.begin();
}

// Linux XP2 RVA 0x214f350
Operation::const_iterator Operation::end() const {
    return m_teams.m_value.end();
}

// Linux XP2 RVA 0x214f3a0
void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_target.edit().Enemy = player;
}

// Linux XP2 RVA 0x214f3c0
void Operation::ForceReadiness() {
    m_forceReady.edit() = true;
}

// Linux XP2 RVA 0x214f610
::FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x215c8c0
void Operation::InitArchive() {
    const Player::ComponentID key{GameCore::PlayerTypes(m_player ? m_player->GetID() : -1), m_controlId.m_value, Player::ComponentID::AI_OPERATION};
    m_syncArchive.SetID(key.GetBits());
}

// XP2 pending 0x215c970
AutoVariableString Operation::toString() const {
    /* XP2 assembly
    0x215c970: push   rbp
    0x215c971: push   r15
    0x215c973: push   r14
    0x215c975: push   r13
    0x215c977: push   r12
    0x215c979: push   rbx
    0x215c97a: sub    rsp,0x18
    0x215c97e: mov    r15,rsi
    0x215c981: mov    rbx,rdi
    0x215c984: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215c989: mov    esi,0x40
    0x215c98e: mov    QWORD PTR [rsp+0x8],rbx
    0x215c993: mov    rdi,rbx
    0x215c996: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215c99b: lea    rdi,[r15+0xb0]
    0x215c9a2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215c9a7: mov    rdx,rax
    0x215c9aa: mov    ecx,DWORD PTR [r15+0x180]
    0x215c9b1: mov    r8d,DWORD PTR [r15+0x188]
    0x215c9b8: mov    r9d,DWORD PTR [r15+0x18c]
    0x215c9bf: mov    r10d,DWORD PTR [r15+0x228]
    0x215c9c6: mov    ebx,DWORD PTR [r15+0x258]
    0x215c9cd: mov    ebp,DWORD PTR [r15+0x240]
    0x215c9d4: sub    rsp,0x8
    0x215c9d8: lea    rsi,[rip+0xccff8a]        # 2e2c969 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x509>
    0x215c9df: mov    eax,0x0
    0x215c9e4: mov    rdi,QWORD PTR [rsp+0x10]
    0x215c9e9: push   rbp
    0x215c9ea: push   rbx
    0x215c9eb: push   r10
    0x215c9ed: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215c9f2: add    rsp,0x20
    0x215c9f6: cmp    BYTE PTR [r15+0x288],0x0
    0x215c9fe: lea    rax,[rip+0xca12b3]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215ca05: lea    rbx,[rip+0xca11d4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215ca0c: cmove  rbx,rax
    0x215ca10: mov    r14d,DWORD PTR [r15+0x1e8]
    0x215ca17: mov    r13d,DWORD PTR [r15+0x1ec]
    0x215ca1e: lea    rdi,[r15+0x2a8]
    0x215ca25: call   1eb6390 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca2a: mov    r12d,eax
    0x215ca2d: lea    rdi,[r15+0x2c0]
    0x215ca34: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ca39: mov    ebp,eax
    0x215ca3b: sub    rsp,0x8
    0x215ca3f: lea    rsi,[rip+0xccff66]        # 2e2c9ac <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x54c>
    0x215ca46: xor    eax,eax
    0x215ca48: mov    rdi,QWORD PTR [rsp+0x10]
    0x215ca4d: mov    rdx,rbx
    0x215ca50: mov    ecx,r14d
    0x215ca53: mov    r8d,r13d
    0x215ca56: mov    r9d,r12d
    0x215ca59: push   rbp
    0x215ca5a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ca5f: add    rsp,0x10
    0x215ca63: add    r15,0x158
    0x215ca6a: mov    rdi,r15
    0x215ca6d: call   1f74ed0 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x215ca72: mov    rbx,rax
    0x215ca75: mov    rdi,r15
    0x215ca78: call   1f78920 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x215ca7d: mov    r15,rax
    0x215ca80: cmp    rbx,r15
    0x215ca83: je     215cb38
    0x215ca89: sub    r15,rbx
    0x215ca8c: add    rbx,0xa0
    0x215ca93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215caa0: cmp    BYTE PTR [rbx-0x8f],0x0
    0x215caa7: lea    r13,[rip+0xca1132]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x215caae: lea    rax,[rip+0xca1203]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x215cab5: cmove  r13,rax
    0x215cab9: cmp    BYTE PTR [rbx-0x90],0x0
    0x215cac0: lea    rbp,[rip+0xcba21a]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cac7: lea    rax,[rip+0xca1118]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cace: cmove  rbp,rax
    0x215cad2: lea    rdi,[rbx-0x88]
    0x215cad9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215cade: mov    r12d,eax
    0x215cae1: mov    r14d,DWORD PTR [rbx-0xc]
    0x215cae5: mov    eax,DWORD PTR [rbx-0x8]
    0x215cae8: mov    QWORD PTR [rsp+0x10],rax
    0x215caed: mov    rdi,rbx
    0x215caf0: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215caf5: mov    r10d,eax
    0x215caf8: mov    eax,0x0
    0x215cafd: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb02: lea    rsi,[rip+0xccfed5]        # 2e2c9de <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x57e>
    0x215cb09: mov    rdx,r13
    0x215cb0c: mov    rcx,rbp
    0x215cb0f: mov    r8d,r12d
    0x215cb12: mov    r9d,r14d
    0x215cb15: push   r10
    0x215cb17: push   QWORD PTR [rsp+0x18]
    0x215cb1b: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215cb20: add    rsp,0x10
    0x215cb24: add    rbx,0x118
    0x215cb2b: add    r15,0xfffffffffffffee8
    0x215cb32: jne    215caa0
    0x215cb38: mov    rax,QWORD PTR [rsp+0x8]
    0x215cb3d: add    rsp,0x18
    0x215cb41: pop    rbx
    0x215cb42: pop    r12
    0x215cb44: pop    r13
    0x215cb46: pop    r14
    0x215cb48: pop    r15
    0x215cb4a: pop    rbp
    0x215cb4b: ret
    0x215cb4c: jmp    215cb4e
    0x215cb4e: mov    rbx,rax
    0x215cb51: mov    rdi,QWORD PTR [rsp+0x8]
    0x215cb56: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215cb5b: mov    rdi,rbx
    0x215cb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215c970);
}

// Linux XP2 RVA 0x215d1a0
int Operation::InitializeDefinitionList(const char* listName, OperationDefList& list) {
    list.clear();
    const int count = Utilities::LoadSortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

// Linux XP2 RVA 0x215d1d0
void Operation::FillInList(OperationDefList& list) {
    auto* db = Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> teams(db->Query(
        "SELECT TEAM.TeamName, TEAM.MinUnits, TEAM.MaxUnits, TEAM.InitialStrengthAdvantage, "
        "TEAM.OngoingStrengthAdvantage, Team.SafeRallyPoint, TEAM.Condition "
        "FROM AiOperationTeams TEAM WHERE TEAM.OperationName = ?", -1));
    std::unique_ptr<Database::IDatabaseQuery1> requirements(db->Query(
        "SELECT REQ.AiType, REQ.MinNumber, REQ.MaxNumber, REQ.MinPercentage, REQ.MaxPercentage, "
        "REQ.ReconsiderWhilePreparing, REQ.AiTypeDependence FROM OpTeamRequirements REQ WHERE REQ.TeamName = ?", -1));
    if (!teams || !requirements) return;

    for (auto& def : list) {
        def.Teams.clear();
        teams->Bind(1, def.OpName.c_str(), false);
        while (teams->Step()) {
            auto& team = def.Teams.emplace_back();
            team.MinUnits = teams->GetInt(1);
            team.MaxUnits = teams->GetInt(2);
            team.StrengthAdvantage = teams->GetFloat(3);
            team.OngoingStrengthAdvantage = teams->GetFloat(4);
            team.SafeRallyPoint = teams->GetBool(5);
            const char* condition = teams->GetText(6);
            team.ConditionHash = condition ? Utilities::MakeHash(condition) : UINT32_MAX;

            requirements->Bind(1, teams->GetText(0), false);
            while (requirements->Step()) {
                auto& req = team.Requirements.emplace_back();
                req.UnitTagHash = static_cast<int>(Utilities::MakeHash(requirements->GetText(0)));
                const char* dependence = requirements->GetText(6);
                req.UnitRequirementHash = dependence ? static_cast<int>(Utilities::MakeHash(dependence)) : -1;
                if (requirements->ColumnType(1) != Database::Null) req.MinUnits = requirements->GetInt(1);
                if (requirements->ColumnType(2) != Database::Null) req.MaxUnits = requirements->GetInt(2);
                req.MinPercentage = requirements->GetFloat(3);
                req.MaxPercentage = requirements->GetFloat(4);
                req.ReconsiderUntilReady = requirements->GetBool(5);
            }
            requirements->Reset();
        }
        teams->Reset();
    }
}

// Linux XP2 RVA 0x215d580
int Operation::ModifyDefinitionList(const char* listName, OperationDefList& list) {
    const int count = Utilities::ModifySortedList<OperationDefList, OperationsListReader>(list, listName);
    FillInList(list);
    return count;
}

// Linux XP2 RVA 0x215d5b0
UnitTypes Operation::GetNeededUnit() const {
    for (const auto& team : m_teams.m_value) {
        const auto unit = team.GetNeededUnit();
        if (unit != UnitTypes{-1}) return unit;
    }
    return UnitTypes{-1};
}

// Linux XP2 RVA 0x215d620
bool Operation::MatchUnitsForFormation(int teamIndex, unsigned combatTag, unsigned civilianTag,
                                       unsigned supportTag, unsigned navalTag) {
    const auto& definitions = Definitions::GetUnitAiTypeDefinitions();
    auto resolve = [&](unsigned hash) {
        if (hash != UINT32_MAX)
            for (const auto& type : definitions)
                if (type->GetAiTypeHash() == hash) return UnitAITypes(type->GetCollectionIndex());
        return UnitAITypes{-1};
    };
    const auto combat = resolve(combatTag);
    const auto civilian = resolve(civilianTag);
    const auto support = resolve(supportTag);
    const auto naval = resolve(navalTag);
    if (teamIndex >= 0)
        return teamIndex >= static_cast<int>(m_teams.m_value.size()) ||
               m_teams.edit()[teamIndex].MatchUnitsForFormation(combat, civilian, support, naval);
    bool ready = true;
    for (auto& team : m_teams.edit())
        ready &= team.MatchUnitsForFormation(combat, civilian, support, naval);
    return ready;
}

// Linux XP2 RVA 0x215dd70
bool Operation::DoesUnitNeedFormation(unsigned unit, unsigned& partner, PlotCoord& location) const {
    for (const auto& team : m_teams.m_value)
        if (team.DoesUnitNeedFormation(unit, partner, location)) return true;
    return false;
}

// Linux XP2 RVA 0x215de60
void Operation::SyncTeamDefs(FAutoVariableBase* teams) {
    auto& archive = static_cast<FAutoArchive::DeltaVariable*>(teams)->archive;
    const auto bits = archive.GetID();
    const Player::ComponentID id{bits};
    auto* owner = static_cast<Operation*>(archive.owner)->m_player;
    if (!owner || !owner->game) throw std::logic_error("unbound operation archive");
    auto& players = owner->game->GetPlayerManager();
    auto* player = players.GetPlayer(int(id.GetPlayer()));
    auto* operation = player && player->military_ai ? player->GetMilitaryAI().EditOperation(id.GetID()) : nullptr;
    if (!operation) throw std::logic_error("unbound military operation in team archive");
    operation->InitializeTeamDefs();
}

// Linux XP2 RVA 0x215dec0
void Operation::InitializeTeamDefs() {
    m_teams.edit().clear();
    const auto& definitions = m_opDefinition.m_value.Teams;
    m_teams.edit().reserve(static_cast<unsigned>(definitions.size()));
    auto* game = Context::Globals::GetGame();
    auto* support = game && game->HasGlobalAi() ? &game->GetGlobalAi().GetOperationsSupport() : nullptr;
    for (const auto& def : definitions) {
        if (def.ConditionHash != UINT32_MAX) {
            if (!support) throw std::logic_error("conditional team requires global AI");
            if (!support->MeetsCondition(def.ConditionHash, this)) continue;
        }
        m_teams.edit().emplace_back().Initialize(m_player, def);
    }
}

// Linux XP2 RVA 0x21618e0
Operation::Operation()
    : m_syncArchive(*this, "AI::Operation", Simulation::Components::CurrentArchiveSync()) {
    m_syncArchive.variables[2].onDeltaDesync = &Operation::SyncTeamDefs;
    // The host supplies registered fields in order, without the version or
    // player prefix of the ordinary Operation save record.
    m_syncArchive.loadFields = [](void* owner, Serialization::IStream& stream) {
        using Simulation::MessageStream::Read;
        auto& op = *static_cast<Operation*>(owner);
        auto& in = stream.bytes;
        stream >> op.m_opDefinition.m_value;
        Read(in, op.m_controlId.m_value);
        unsigned count;
        Read(in, count);
        auto& teams = op.m_teams.m_value;
        teams.clear();
        for (unsigned i = 0; i < count; ++i) stream >> teams.emplace_back();
        stream >> op.m_target.m_value;
        Read(in, op.m_rallyPoint.m_value);
        Read(in, op.m_blockedTurns.m_value);
        stream >> op.m_backupTarget.m_value;
        Read(in, op.m_forceTargetSwitch.m_value);
        Read(in, op.m_opStrength.m_value);
        Read(in, op.m_targetStrength.m_value);
        Read(in, op.m_currentCombatStrength.m_value);
        Read(in, op.m_forceReady.m_value);
        Read(in, op.m_warReady.m_value);
        Read(in, op.m_isEmergency.m_value);
        Read(in, op.m_treeControlId.m_value);
        unsigned tree;
        Read(in, tree);
        if (tree != UINT32_MAX && (!op.m_player || !op.m_player->behavior_trees))
            throw std::invalid_argument("operation archive requires a tree manager");
        op.m_treeManagerId.m_value = tree;
    };
}

// Linux XP2 RVA 0x2162060
Operation::~Operation() {
    Uninitialize();
}

// Linux XP2 RVA 0x2162240
void Operation::Uninitialize() {
    m_teams.edit().clear();
    m_knownEnemies.clear();
    m_knownEnemyDistricts.clear();
    if (m_treeManagerId.m_value == UINT32_MAX) return;
    m_player->GetBehaviorTreeManager().RemoveTree(m_treeManagerId.m_value);
    m_treeManagerId.edit() = UINT32_MAX;
    m_treeControlId.edit() = UINT32_MAX;
}

// Linux XP2 RVA 0x2162370
bool Operation::Initialize(GameCore::Player::Instance * player, unsigned id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally) {
    if (player->game->GetConfiguration(player->GetID()).IsHuman()) return false;
    m_player = player;
    m_blockedTurns.edit() = 0;
    SetControlId(id);
    const auto* map = Context::Globals::GetMap();
    m_teams.edit().clear();
    m_opDefinition.edit() = def;
    m_target.edit().Enemy = enemy;
    m_target.edit().TargetType = def.TargetType;
    if (target.IsValid()) resolveDistrict(*this, target, map);
    m_target.edit().Location = target;
    InitializeTeamDefs();
    SetTargetAndRallyPoints(target, rally);
    if (!def.BehaviorTreeName.empty()) {
        auto& manager = m_player->GetBehaviorTreeManager();
        if (auto* tree = manager.CreateOneUseBehaviorTree(def.BehaviorTreeName.c_str(), "Operation")) {
            tree->AddToAiControl(*m_player, def.Priority);
            tree->AssignOperation(this);
            m_treeControlId.edit() = tree->GetControlId();
            m_treeManagerId.edit() = tree->GetTreeId();
        }
    }
    UpdateEnemyInfo();
    UpdateUnits(true, true);
    return true;
}

// Linux XP2 RVA 0x2162610
void Operation::SetTargetAndRallyPoints(const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally) {
    m_target.edit().Location = target;
    m_rallyPoint.edit() = rally;
    for (auto& team : m_teams.edit()) {
        team.SetRallyPoint(m_rallyPoint.m_value);
        team.SetTargetPoint(m_target.m_value.Location);
    }
}

// Linux XP2 RVA 0x21626b0
void Operation::UpdateEnemyInfo() {
    if (m_forceTargetSwitch.m_value && m_backupTarget.m_value.Location.IsValid()) {
        SwitchToBackupTarget();
    }
    const auto& game = *m_player->game;
    const auto* targets = m_player->external_targets ? &m_player->GetTargets() : nullptr;
    m_knownEnemyDistricts.clear();
    m_targetStrength.edit() = 0;
    m_knownEnemies.clear();
    CivKnowledge::ArmyInfo army;
    int enemyStrength = 0;
    const int enemy = int(m_target.m_value.Enemy);
    for (int player : game.GetAliveIDs()) {
        if (!targets) throw std::logic_error("missing operation targets");
        if (player != enemy) {
            if (enemy != -1) continue;
            const auto* relations = Simulation::Diplomacy::operationRelations(game);
            const auto* wars = relations ? relations : targets->relations;
            if (!wars) throw std::logic_error("missing operation diplomacy");
            if (!wars->IsAtWar(m_player->GetID(), player)) continue;
        }
        const auto& knowledge = targets->GetKnowledgeBase();
        const int strength = knowledge.GetArmyAt(PlayerTypes(player), m_target.m_value.Location, 3, army, 0, 2, false);
        if (player == enemy) enemyStrength = strength;
        m_targetStrength.edit() = int(unsigned(m_targetStrength.m_value) + strength);
        for (unsigned i = 0; i < knowledge.NumKnownCities(); ++i) {
            const auto& city = knowledge.GetKnownCity(i);
            if (city.OwnedBy(PlayerTypes(player)) && game.map->GetPlotDistance(city.GetLocation(), m_target.m_value.Location) <= 3)
                m_knownEnemyDistricts.emplace_back(city);
        }
        for (const auto& unit : army) {
            auto found = std::ranges::find(m_knownEnemies, unit.UnitType, &CivKnowledge::ArmyUnitInfo::UnitType);
            if (found == m_knownEnemies.end()) m_knownEnemies.emplace_back(unit);
            else found->Num += unit.Num;
        }
    }
    bool adjusted = enemy != -1 && !game.IsMajor(enemy);
    for (const auto& city : m_knownEnemyDistricts) {
        m_targetStrength.edit() = int(unsigned(m_targetStrength.m_value) + city.GetDefense(false));
        if (city.GetDefense(false) <= 0 || adjusted) continue;
        const auto* stats = game.GetPlayer(int(city.GetId().GetOwner()))->GetStats();
        const int melee = stats->GetMaxMeleeStrengthTrained();
        adjusted = true;
        if (enemyStrength < melee)
            m_targetStrength.edit() = int(unsigned(m_targetStrength.m_value) + melee - enemyStrength);
    }
}

// Linux XP2 RVA 0x2162b20
void Operation::UpdateUnits(bool lockTeamUnits, bool clearNewUnits) {
    m_opStrength.edit() = 0;
    if (matchesTarget(*this, GetOpDef().TargetType, "TARGET_NAVAL_SUPERIORITY")) {
        if (auto* tree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.m_value)) {
            const auto era = m_player->GetEra();
            if (era != -1) {
                FixedPointT<8> value;
                value = int(unsigned(m_player->game->config.eras.at(era).chronology) * 100);
                tree->SetPresentValue(value);
            }
        }
    }
    std::vector<unsigned> ids;
    m_player->GetAiControlManager().GetMyUnits(m_treeControlId.m_value, ids);
    bool assigned = false;
    for (const auto id : ids) {
        bool found = false;
        for (const auto& team : m_teams.m_value)
            found |= std::find(team.begin(), team.end(), id) != team.end();
        if (found) continue;
        auto* unit = m_player->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        m_teams.edit().at(0).AssignToTeam(unit);
        assigned = true;
    }
    for (auto& team : m_teams.edit()) {
        const auto* enemy = int(m_target.m_value.Enemy) == -1 ? nullptr : m_player->game->GetPlayer(int(m_target.m_value.Enemy));
        FixedPointT<8> strength;
        strength = m_targetStrength.m_value;
        const int delta = team.UpdateUnits(m_treeControlId.m_value, strength, enemy, lockTeamUnits, clearNewUnits && !assigned);
        m_opStrength.edit() = int(unsigned(m_opStrength.m_value) + unsigned(delta));
        if (m_opDefinition.m_value.UpdateTeamPoints) team.UpdateMovePoints();
    }
    m_currentCombatStrength.edit() = 0;
    for (auto& team : m_teams.edit()) {
        const auto delta = team.FindBattleLinesAgainst(m_target.m_value.Enemy, m_opDefinition.m_value.OpName.c_str());
        m_currentCombatStrength.edit() = int(unsigned(m_currentCombatStrength.m_value) + unsigned(delta));
    }
}

// Linux XP2 RVA 0x2162f10
bool Operation::IsActive() const {
    return m_treeControlId.m_value != UINT32_MAX && m_player->GetAiControlManager().Find(m_treeControlId.m_value);
}

// Linux XP2 RVA 0x2162f60
bool Operation::MeetsMinimumRequirements() const {
    bool met = true;
    for (const auto& team : m_teams.m_value) met &= team.MeetsMinimumRequirements();
    return met;
}

// Linux XP2 RVA 0x2162fb0
bool Operation::IsReady() const {
    const auto* tree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.m_value);
    if (m_forceReady.m_value || (tree && !tree->CanRecruit())) return true;
    bool ready = true;
    for (const auto& team : m_teams.m_value) ready &= team.IsReady(m_player, m_isEmergency.m_value);
    return ready;
}

// Linux XP2 RVA 0x2163060
bool Operation::IsFullStrength() const {
    const auto* tree = m_player->GetBehaviorTreeManager().FindById(m_treeManagerId.m_value);
    if (m_forceReady.m_value || (tree && !tree->CanRecruit())) return true;
    bool full = true;
    for (const auto& team : m_teams.m_value) full &= team.IsFullStrengfth(m_player, false);
    return full;
}

// Linux XP2 RVA 0x21630f0
bool Operation::IsFinished() const {
    const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
    const auto type = m_target.m_value.TargetType;
    if (matchesTarget(*this, type, "TARGET_BARBARIAN_CAMP")) {
        for (const auto& camp : knowledge.GetKnownBarbCamps())
            if (camp.GetLocation() == m_target.m_value.Location) return false;
        return true;
    }
    if (matchesTarget(*this, type, "TARGET_ENEMY_COMBAT_DISTRICT") ||
        matchesTarget(*this, type, "TARGET_ENEMY_PASSIVE_DISTRICT")) {
        for (const auto& city : knowledge.GetKnownCities())
            if (city.GetLocation() == m_target.m_value.Location) return false;
        return true;
    }
    return !matchesTarget(*this, type, "TARGET_FRIENDLY_CITY") &&
           !matchesTarget(*this, type, "TARGET_SETTLE_LOCATION");
}

// Linux XP2 RVA 0x2163230
void Operation::SwitchToBackupTarget() {
    if (!m_backupTarget.m_value.Location.IsValid()) return;
    const auto enemy = m_target.m_value.Enemy;
    m_target.edit() = m_backupTarget.m_value;
    m_target.edit().Enemy = enemy;
    resolveDistrict(*this, m_backupTarget.m_value.Location, Context::Globals::GetMap());
    for (auto& team : m_teams.edit()) {
        team.SetTargetPoint(m_target.m_value.Location);
        if (m_target.m_value.Rally.IsValid()) team.SetRallyPoint(m_target.m_value.Rally);
    }
    m_forceTargetSwitch.edit() = false;
}

// Linux XP2 RVA 0x2163380
void Operation::SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval) {
    if (eval.IsValid()) {
        m_backupTarget.edit().Enemy = eval.GetEnemy();
        m_backupTarget.edit().Location = eval.GetTarget();
        m_backupTarget.edit().Rally = eval.GetRally();
        m_backupTarget.edit().TargetType = eval.GetOp()->TargetType;
    }
    const bool valid = IsTargetValid(true);
    m_blockedTurns.edit() = valid ? 0 : int(unsigned(m_blockedTurns.m_value) + 1);
}

// Linux XP2 RVA 0x2163470
bool Operation::IsTargetValid(bool checkForBlocked) const {
    const auto type = m_target.m_value.TargetType;
    const auto& location = m_target.m_value.Location;
    if (matchesTarget(*this, type, "TARGET_ENEMY_COMBAT_DISTRICT")) {
        const auto& targets = m_player->GetTargets();
        if (!m_target.m_value.TargetId.IsValid()) return false;
        const auto* sites = targets.sites_;
        if (!sites) throw std::logic_error("missing operation district world");
        const auto* district = sites->EditDistrict(m_target.m_value.TargetId);
        if (!district) return false;
        const auto* city = district->GetCity(*sites);
        if (!city) return false;
        const auto id = city->GetComponentID();
        const auto& knowledge = targets.GetKnowledgeBase();
        for (const auto& known : knowledge.GetKnownCities()) {
            if (!(known.GetId() == id)) continue;
            if (known.GetNumDefenses() <= known.GetNumDefensiveDistricts() ||
                m_opDefinition.m_value.TargetParameter == 1) return true;
            return canDamageDistrict(*this, *district, *city, knowledge);
        }
        return false;
    }
    if (matchesTarget(*this, type, "TARGET_ALLY_SUPPORT")) {
        if (!location.IsValid()) return false;
        const auto& targets = m_player->GetTargets();
        const auto& knowledge = targets.GetKnowledgeBase();
        CivKnowledge::ArmyInfo army;
        const auto near = [&](PlayerTypes other) {
            return static_cast<unsigned>(other) < knowledge.m_playerArmies.size() &&
                   knowledge.GetArmyAt(other, location, 6, army, 10, 2, false) > 0;
        };
        if (!near(m_target.m_value.Enemy)) return false;
        const auto& game = *m_player->game;
        const auto* relations = Simulation::Diplomacy::operationRelations(game);
        const auto* wars = relations ? relations : targets.relations;
        if (!wars) throw std::logic_error("missing operation diplomacy");
        const int owner = m_player->GetID();
        const int partner = int(m_target.m_value.Enemy);
        if (wars->IsAllied(owner, partner)) {
            for (int other : game.GetAliveMajorIDs())
                if (wars->IsAtWar(owner, other) && near(PlayerTypes(other))) return true;
            return false;
        }
        // IsFightingAnyJointWarWith (0x2aabb80) tests this same lookup against -1.
        if (!relations) throw std::logic_error("missing operation joint war relations");
        const int target = relations->GetJointWarTarget(owner, partner);
        return target != -1 && near(PlayerTypes(target));
    }
    if (matchesTarget(*this, type, "TARGET_SETTLE_LOCATION")) {
        if (!location.IsValid()) return false;
        const auto& game = *m_player->game;
        if (!game.visibility) throw std::logic_error("missing settlement visibility");
        const auto& visibility = m_player->GetVisibility(*game.visibility);
        const auto* plot = game.map->GetPlot(location);
        const int owner = m_player->GetID();
        const auto& cities = m_player->roster->player.world.cities;
        if (plot && !cities.IsValidFoundLocation(owner, plot->GetLocation())) return false;
        if (!visibility.IsVisible(location) || !plot) return true;
        const auto& grants = cities.grants;
        if (grants.occupants.GetUnitCount(location) <= 0) return true;
        for (const auto& key : grants.occupants.GetUnits(location)) {
            const auto roster = grants.players.find(int(key.GetOwner()));
            if (roster == grants.players.end()) continue;
            const auto* unit = roster->second.units.Slots().Find(key.GetID());
            if (!unit || unit->GetOwner() == owner) continue;
            const auto* relations = Simulation::Diplomacy::operationRelations(game);
            const auto* wars = relations ? relations : m_player->GetTargets().relations;
            if (!wars) throw std::logic_error("missing settlement diplomacy");
            if (!wars->IsAtWar(owner, unit->GetOwner()))
                return m_blockedTurns.m_value <= 2 && !checkForBlocked;
        }
        return true;
    }
    if (matchesTarget(*this, type, "TARGET_BARBARIAN_CAMP")) {
        for (const auto& camp : m_player->GetTargets().GetKnowledgeBase().GetKnownBarbCamps())
            if (camp.GetLocation() == location) return true;
        return false;
    }
    return matchesTarget(*this, type, "TARGET_SCRIPT_SUPPLIED") ||
           matchesTarget(*this, type, "TARGET_DISASTER_CAPABLE");
}

// Linux XP2 RVA 0x2163c80
void Operation::ClearBackupTarget() {
    m_backupTarget.edit().Enemy = PlayerTypes{-1};
    m_backupTarget.edit().Location = PlotCoord::Default();
    m_backupTarget.edit().Rally = PlotCoord::Default();
    m_backupTarget.edit().TargetType = AiTargetType{-1};
}

// XP2 pending 0x2163cf0
void Operation::LogStatus() const {
    /* XP2 assembly
    0x2163cf0: push   rbp
    0x2163cf1: push   r15
    0x2163cf3: push   r14
    0x2163cf5: push   r13
    0x2163cf7: push   r12
    0x2163cf9: push   rbx
    0x2163cfa: push   rax
    0x2163cfb: mov    r12,rdi
    0x2163cfe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2163d03: mov    rdi,rax
    0x2163d06: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2163d0b: mov    r14d,eax
    0x2163d0e: mov    rdi,QWORD PTR [r12+0x98]
    0x2163d16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2163d1b: mov    r15d,eax
    0x2163d1e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2163d23: mov    rcx,QWORD PTR [rax]
    0x2163d26: mov    esi,0x52137a3f
    0x2163d2b: mov    rdi,rax
    0x2163d2e: call   QWORD PTR [rcx+0x48]
    0x2163d31: test   rax,rax
    0x2163d34: je     2163d9d
    0x2163d36: mov    rcx,QWORD PTR [rax]
    0x2163d39: mov    rdi,rax
    0x2163d3c: call   QWORD PTR [rcx+0x38]
    0x2163d3f: test   al,al
    0x2163d41: je     2163d9d
    0x2163d43: lea    r13,[r12+0x158]
    0x2163d4b: mov    rdi,r13
    0x2163d4e: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d53: test   eax,eax
    0x2163d55: je     2163d9d
    0x2163d57: add    r12,0xb0
    0x2163d5e: xor    ebx,ebx
    0x2163d60: mov    rdi,r13
    0x2163d63: mov    rsi,rbx
    0x2163d66: call   1f2ed20 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2163d6b: mov    rbp,rax
    0x2163d6e: mov    rdi,r12
    0x2163d71: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2163d76: mov    rdi,rbp
    0x2163d79: mov    esi,r14d
    0x2163d7c: mov    edx,r15d
    0x2163d7f: mov    rcx,rax
    0x2163d82: mov    r8d,ebx
    0x2163d85: call   1f78600 <GameCore::AI::Operation::OperationTeam::LogStatus(int, GameCore::PlayerTypes, char const*, unsigned int) const@plt>
    0x2163d8a: add    rbx,0x1
    0x2163d8e: mov    rdi,r13
    0x2163d91: call   1e78070 <Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2163d96: mov    eax,eax
    0x2163d98: cmp    rbx,rax
    0x2163d9b: jb     2163d60
    0x2163d9d: add    rsp,0x8
    0x2163da1: pop    rbx
    0x2163da2: pop    r12
    0x2163da4: pop    r13
    0x2163da6: pop    r14
    0x2163da8: pop    r15
    0x2163daa: pop    rbp
    0x2163dab: ret
    */
    xp2::unimplemented(0x2163cf0);
}

// Linux XP2 RVA 0x2163db0
bool Operation::ChooseForRecruiting(std::vector<Unit::Instance*>& possibleUnits, bool ongoingRecruitment, int range) {
    const auto* enemy = int(m_target.m_value.Enemy) == -1 ? nullptr : m_player->game->GetPlayer(int(m_target.m_value.Enemy));
    // Only the first team sees the original offer order. Later teams get the sorted remainder.
    auto candidates = possibleUnits;
    std::vector<Unit::Instance*> selected, remaining;
    selected.reserve(possibleUnits.size());
    remaining.reserve(possibleUnits.size());
    auto byId = [](const auto* a, const auto* b) { return a->GetID() < b->GetID(); };
    std::sort(possibleUnits.begin(), possibleUnits.end(), byId);
    const String::Basic name(m_opDefinition.m_value.OpName.c_str());
    for (auto& team : m_teams.edit()) {
        team.ChooseForRecruiting(candidates, FixedPoint{m_targetStrength.m_value}, enemy, ongoingRecruitment, range, name);
        std::sort(candidates.begin(), candidates.end(), byId);
        selected.insert(selected.end(), candidates.begin(), candidates.end());
        remaining.clear();
        std::set_difference(possibleUnits.begin(), possibleUnits.end(), candidates.begin(), candidates.end(),
                            std::back_inserter(remaining), byId);
        possibleUnits.swap(remaining);
        candidates = possibleUnits;
    }
    possibleUnits = selected;
    return !possibleUnits.empty();
}

// Linux XP2 RVA 0x2164060
bool Operation::AssignToTeam(GameCore::Unit::Instance * unit, unsigned int teamNumber) {
    if (m_treeControlId.m_value == UINT32_MAX || teamNumber >= m_teams.m_value.size()) return false;
    if (teamNumber == 0) {
        for (const auto& team : m_teams.m_value)
            if (team.HasUnit(unit)) return true;
    }

    unit->SetAiController(m_treeControlId.m_value);
    if (m_player && m_player->ai_control) {
        auto* view = m_player->GetAiControlManager().findUnit(unit->GetID());
        if (view && view->record == unit) view->controller = m_treeControlId.m_value;
    }
    m_teams.edit()[teamNumber].AssignToTeam(unit);
    return true;
}

// Linux XP2 RVA 0x2164160
void Operation::RemoveUnit(GameCore::Unit::Instance * unit) {
    unit->SetAiController(UINT32_MAX);
    if (m_player && m_player->ai_control) {
        auto* view = m_player->GetAiControlManager().findUnit(unit->GetID());
        if (view && view->record == unit) view->controller = UINT32_MAX;
    }
    // XP2 copies each team at 0x21641c6. UpdateUnits later prunes the live roster.
    for (auto team : m_teams.edit()) team.RemoveUnit(unit->GetID());
}

// Linux XP2 RVA 0x2167480
void Operation::SetControlId(unsigned id) {
    m_controlId.edit() = id;
    InitArchive();
}

// Linux XP2 RVA 0x26d7620
Operation::iterator Operation::begin() {
    return m_teams.edit().begin();
}

// Linux XP2 RVA 0x26d7640
Operation::iterator Operation::end() {
    return m_teams.edit().end();
}

// Linux XP2 RVA 0x26e6170
void Operation::ForceTargetSwitch() {
    m_forceTargetSwitch.edit() = true;
}

// Linux XP2 RVA 0x2702c30
bool Operation::IsEmergencyOperation() const {
    return m_isEmergency.m_value;
}

// Linux XP2 RVA 0x2702c80
bool Operation::HasBackupTarget() const {
    return m_backupTarget.m_value.Location.IsValid() && m_backupTarget.m_value.TargetType == m_target.m_value.TargetType;
}

// Linux XP2 RVA 0x2702cf0
int Operation::GetTargetStrength() const {
    return m_targetStrength.m_value;
}

// Linux XP2 RVA 0x2702ea0
const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}

// Linux XP2 RVA 0x2702eb0
void Operation::SetWarReady(bool ready) {
    m_warReady.edit() = ready;
}

unsigned& Operation::editControlId() { return m_controlId.edit(); }
GameCore::PlotCoord& Operation::editRallyPoint() { return m_rallyPoint.edit(); }
bool& Operation::editForceTargetSwitch() { return m_forceTargetSwitch.edit(); }
OperationDef& Operation::editOpDefinition() { return m_opDefinition.edit(); }
const Operation::Teams& Operation::teams() const { return m_teams.m_value; }
Operation::Teams& Operation::editTeams() { return m_teams.edit(); }
const OperationTarget& Operation::target() const { return m_target.m_value; }
OperationTarget& Operation::editTarget() { return m_target.edit(); }
const GameCore::PlotCoord& Operation::rallyPoint() const { return m_rallyPoint.m_value; }
int Operation::blockedTurns() const { return m_blockedTurns.m_value; }
int& Operation::editBlockedTurns() { return m_blockedTurns.edit(); }
const OperationTarget& Operation::backupTarget() const { return m_backupTarget.m_value; }
OperationTarget& Operation::editBackupTarget() { return m_backupTarget.edit(); }
bool Operation::forceTargetSwitch() const { return m_forceTargetSwitch.m_value; }
int& Operation::editOpStrength() { return m_opStrength.edit(); }
int& Operation::editTargetStrength() { return m_targetStrength.edit(); }
int Operation::currentCombatStrength() const { return m_currentCombatStrength.m_value; }
int& Operation::editCurrentCombatStrength() { return m_currentCombatStrength.edit(); }
bool Operation::forceReady() const { return m_forceReady.m_value; }
bool& Operation::editForceReady() { return m_forceReady.edit(); }
unsigned& Operation::editTreeControlId() { return m_treeControlId.edit(); }
unsigned& Operation::editTreeManagerId() { return m_treeManagerId.edit(); }

} // namespace GameCore::AI::Operation

namespace Simulation::Diplomacy {

const GameCore::Game::DiplomaticRelations* operationRelations(const Initialization::Initializer& game) {
    if (const auto* state = game.player_lifecycle.diplomacy) return &state->contacts.relations;
    return game.components ? GameCore::Game::DiplomaticRelations::Get(*game.components) : nullptr;
}

} // namespace Simulation::Diplomacy
