#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Player/Stats.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "Hex/Functions.hpp"
#include <algorithm>

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214f360
const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    return m_opPositions[int(point)];
}

// Linux XP2 RVA 0x214f370
OperationTeam::const_iterator OperationTeam::begin() const {
    return m_teamMembers.data();
}

// Linux XP2 RVA 0x214f380
OperationTeam::const_iterator OperationTeam::end() const {
    return m_teamMembers.data() + m_teamMembers.size();
}

// Linux XP2 RVA 0x215c8b0
void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    m_player = player;
    m_teamDef = &def;
}

// XP2 pending 0x215cd50
AutoVariableString OperationTeam::toString() const {
    /* XP2 assembly
    0x215cd50: push   r15
    0x215cd52: push   r14
    0x215cd54: push   r12
    0x215cd56: push   rbx
    0x215cd57: push   rax
    0x215cd58: mov    r12,rsi
    0x215cd5b: mov    r14,rdi
    0x215cd5e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cd63: mov    esi,0x40
    0x215cd68: mov    rdi,r14
    0x215cd6b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cd70: cmp    BYTE PTR [r12+0x11],0x0
    0x215cd76: lea    rax,[rip+0xca0e69]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x215cd7d: lea    rcx,[rip+0xcb9f5d]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x215cd84: mov    rdx,rcx
    0x215cd87: cmove  rdx,rax
    0x215cd8b: cmp    BYTE PTR [r12+0x10],0x0
    0x215cd91: cmove  rcx,rax
    0x215cd95: cmp    BYTE PTR [r12+0x90],0x0
    0x215cd9e: lea    rax,[rip+0xe3fa23]        # 2f9c7c8 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x478>
    0x215cda5: lea    r9,[rip+0xccf95a]        # 2e2c706 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2a6>
    0x215cdac: cmove  r9,rax
    0x215cdb0: mov    r8d,DWORD PTR [r12+0x14]
    0x215cdb5: mov    r10d,DWORD PTR [r12+0x94]
    0x215cdbd: mov    ebx,DWORD PTR [r12+0x98]
    0x215cdc5: lea    rsi,[rip+0xccf8ef]        # 2e2c6bb <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x25b>
    0x215cdcc: mov    eax,0x0
    0x215cdd1: mov    rdi,r14
    0x215cdd4: push   rbx
    0x215cdd5: push   r10
    0x215cdd7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cddc: add    rsp,0x10
    0x215cde0: lea    r15,[rip+0xccf923]        # 2e2c70a <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2aa>
    0x215cde7: xor    ebx,ebx
    0x215cde9: nop    DWORD PTR [rax+0x0]
    0x215cdf0: mov    ecx,DWORD PTR [r12+rbx*8+0xe8]
    0x215cdf8: mov    r8d,DWORD PTR [r12+rbx*8+0xec]
    0x215ce00: xor    eax,eax
    0x215ce02: mov    rdi,r14
    0x215ce05: mov    rsi,r15
    0x215ce08: mov    edx,ebx
    0x215ce0a: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce0f: add    rbx,0x1
    0x215ce13: cmp    rbx,0x6
    0x215ce17: jb     215cdf0
    0x215ce19: lea    rbx,[r12+0x18]
    0x215ce1e: mov    rdi,rbx
    0x215ce21: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ce26: mov    ecx,eax
    0x215ce28: lea    rsi,[rip+0xccf8ea]        # 2e2c719 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2b9>
    0x215ce2f: xor    eax,eax
    0x215ce31: mov    rdi,r14
    0x215ce34: mov    edx,ecx
    0x215ce36: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce3b: mov    rdi,r14
    0x215ce3e: mov    rsi,rbx
    0x215ce41: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce46: lea    rsi,[rip+0xccf8de]        # 2e2c72b <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2cb>
    0x215ce4d: xor    eax,eax
    0x215ce4f: mov    rdi,r14
    0x215ce52: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x215ce57: add    r12,0xa0
    0x215ce5e: mov    rdi,r14
    0x215ce61: mov    rsi,r12
    0x215ce64: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215ce69: mov    rax,r14
    0x215ce6c: add    rsp,0x8
    0x215ce70: pop    rbx
    0x215ce71: pop    r12
    0x215ce73: pop    r14
    0x215ce75: pop    r15
    0x215ce77: ret
    0x215ce78: jmp    215ce7a
    0x215ce7a: mov    rbx,rax
    0x215ce7d: mov    rdi,r14
    0x215ce80: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215ce85: mov    rdi,rbx
    0x215ce88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cd50);
}

// Linux XP2 RVA 0x215d610
GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    return m_neededUnit;
}

// Linux XP2 RVA 0x215d910
bool OperationTeam::MatchUnitsForFormation(UnitAITypes combatTag, UnitAITypes civilianTag,
                                           UnitAITypes supportTag, UnitAITypes /*navalTag*/) {
    m_formationPairs.clear();
    constexpr UnitAITypes none{-1};
    const bool hasPartnerTag = civilianTag != none || supportTag != none;
    std::vector<const Unit::Instance*> escorts;
    if (combatTag != none) {
        for (auto id : m_teamMembers) {
            const auto* unit = m_player->EditUnits()->FindByID(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            auto& grants = *m_player->game->grants;
            if (Simulation::Harvest::GetFormationClass(grants, *unit) != 0 ||
                !UnitProduction::HasUnitAiType(UnitTypes(unit->GetType()), combatTag) || !hasPartnerTag) continue;
            const auto* group = m_player->GetUnits()->movement.GetFormation(unit->GetID());
            if (!group->IncludesUnitOfClass(grants, 2) && !group->IncludesUnitOfClass(grants, 1))
                escorts.push_back(unit);
        }
    }
    if (!hasPartnerTag) return true;
    bool ready = true;
    for (auto id : m_teamMembers) {
        const auto* unit = m_player->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto type = UnitTypes(unit->GetType());
        const bool eligible = UnitProduction::HasUnitAiType(type, civilianTag) ||
                              UnitProduction::HasUnitAiType(type, supportTag);
        auto& grants = *m_player->game->grants;
        const auto category = Simulation::Harvest::GetFormationClass(grants, *unit);
        if (!eligible || combatTag == none || (category != 2 && category != 1) ||
            unit->operations.IsDelayedDeath()) continue;
        if (m_player->GetUnits()->movement.GetFormation(unit->GetID())->IncludesUnitOfClass(grants, 0))
            continue;

        const Unit::Instance* best = nullptr;
        unsigned bestTurns = 4;
        FixedPointT<8> bestMoves{};
        for (const auto* escort : escorts) {
            const auto* planner = escort->GetAiPlanner();
            unsigned turns;
            FixedPointT<8> moves;
            if (!planner || !planner->TurnsTo(unit->GetLocation(), turns, moves)) continue;
            if (turns < bestTurns || (turns == bestTurns && moves.raw < bestMoves.raw)) {
                bestTurns = turns;
                bestMoves = moves;
                best = escort;
            }
        }
        if (!best) continue;
        m_formationPairs.push_back({unit->GetID(), best->GetID(), unit->GetLocation()});
        if (bestTurns > 1) ready = false;
    }
    return ready;
}

// Linux XP2 RVA 0x215dde0
bool OperationTeam::DoesUnitNeedFormation(unsigned unit, unsigned& partner, PlotCoord& location) const {
    for (const auto& pair : m_formationPairs) {
        if (pair.FirstUnit == unit) partner = pair.SecondUnit;
        else if (pair.SecondUnit == unit) partner = pair.FirstUnit;
        else continue;
        location = pair.Location;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x215e180
OperationTeam::OperationTeam()
    : m_player(nullptr), m_teamDef(nullptr), m_isAtMinimums(false), m_isReady(false),
      m_isFullStrength(false), m_neededUnit{-1}, m_hasEnemiesNear(false) {
    m_opPositions.fill(Simulation::PlotCoord::Default());
}

// Linux XP2 RVA 0x215e2f0
OperationTeam::~OperationTeam() = default;

// Linux XP2 RVA 0x215e350
bool OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    if (!isEmergency || m_isReady) return m_isReady;
    const auto target = Simulation::PlotCoord::Copy(m_opPositions[1]);
    const auto* units = player->GetUnits();
    const auto& map = *player->game->map;
    for (auto id : m_teamMembers) {
        const auto* unit = RecycledIDContainer<const Unit::Instance>::Find(units->units, id);
        if (unit && map.GetPlotDistance(target, unit->GetLocation()) < 4) return true;
    }
    return m_isReady;
}

// Linux XP2 RVA 0x215e410
bool OperationTeam::IsFullStrengfth(const Player::Instance*, bool) const {
    return m_isFullStrength;
}

// Linux XP2 RVA 0x215e420
int OperationTeam::UpdateUnits(unsigned controllingTree, FixedPointT<8> enemyStrength, const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits) {
    if (!m_player) return 0;
    auto find = [&](unsigned id) { return m_player->EditUnits()->FindByID(id); };
    if (controllingTree != UINT32_MAX) {
        std::erase_if(m_teamMembers, [&](unsigned id) {
            auto* unit = find(id);
            return !unit || unit->operations.IsDelayedDeath() || unit->controller != controllingTree;
        });
        if (clearNewUnits) m_newTeamMembers.clear();
    }

    const auto& requirements = m_teamDef->Requirements;
    m_perRequirement.assign(requirements.size(), 0);
    std::vector<bool> active(requirements.size(), true);
    const bool wasReady = m_isReady;
    m_isReady = false;
    m_isAtMinimums = true;
    unsigned strength = 0;
    auto hasTag = [](const Unit::Instance& unit, int hash) {
        const auto* def = Definitions::GetUnitDefinitions().At(unit.GetType());
        return std::ranges::any_of(def->GetAiInfoCollection(), [hash](const auto* info) {
            return info->GetAiTypeHash() == unsigned(hash);
        });
    };
    for (unsigned id : m_teamMembers) {
        auto* unit = find(id);
        if (!unit) continue;
        const auto& type = m_player->game->grants->types.at(unit->GetType());
        const Simulation::Stats::Unit stats{unit->health, unit->GetType(), type.domain, type.ranged,
                                    type.bombard, unit->hero_ranged_modifier};
        strength += unsigned(std::max(unit->health.GetCombat(false), stats.GetRangedCombat()));
        strength -= unsigned(int(float(stats.GetDamage()) * .1f));
        for (std::size_t i = 0; i < requirements.size(); ++i) {
            const auto& req = requirements[i];
            if (hasTag(*unit, req.UnitTagHash)) {
                if (req.ReconsiderUntilReady && !lockTeams &&
                    Simulation::FormationCommands::GetUnitCount(*m_player->GetUnits()->movement.GetFormation(id)) == 1) {
                    unit->SetAiController(UINT32_MAX);
                    if (m_player->ai_control) {
                        auto* view = m_player->GetAiControlManager().findUnit(id);
                        if (view && view->record == unit) view->controller = UINT32_MAX;
                    }
                } else {
                    ++m_perRequirement[i];
                }
            }
            if (req.UnitRequirementHash != -1) {
                active[i] = std::ranges::any_of(m_teamMembers, [&](unsigned other) {
                    const auto* member = find(other);
                    return member && hasTag(*member, req.UnitRequirementHash);
                });
            }
        }
    }

    const auto previous = m_neededUnit;
    m_neededUnit = UnitTypes{-1};
    const auto count = size();
    std::vector<unsigned> satisfied, missing, forbidden;
    for (std::size_t i = 0; i < requirements.size(); ++i) {
        if (!active[i]) continue;
        const auto& req = requirements[i];
        const int have = m_perRequirement[i];
        const float minimum = req.MinPercentage * float(count);
        // Readiness truncates the percentage. Recruitment tests the full fraction.
        const bool absolute = req.MinUnits >= 0;
        m_isAtMinimums &= have >= (absolute ? req.MinUnits : int(minimum));
        const bool need = absolute ? have < req.MinUnits : float(have) < minimum;
        (need ? missing : satisfied).push_back(unsigned(req.UnitTagHash));
        if (req.MaxUnits >= 0 ? have >= req.MaxUnits :
            float(have + 1) > req.MaxPercentage * float(count + 1))
            forbidden.push_back(unsigned(req.UnitTagHash));
    }
    auto enough = [&](float multiplier) {
        if (multiplier == 0) return true;
        FixedPointT<8> factor;
        factor = multiplier;
        const auto extra = m_player->GetMilitaryAI().GetOperationAdvantage(factor, enemy, enemyStrength);
        return int(strength) >= FixedPointT<8>::AsInt(int(unsigned(extra.raw) + unsigned(enemyStrength.raw)));
    };
    m_isReady = m_isAtMinimums && enough(m_teamDef->StrengthAdvantage);
    m_isFullStrength = m_isReady && enough(m_teamDef->OngoingStrengthAdvantage);

    auto& production = m_player->GetGrandStrategicAI().GetUnitProduction();
    const auto& desired = missing.empty() ? satisfied : missing;
    if (int(previous) != -1 && wasReady == m_isReady &&
        production.HasUnitTagHashes(previous, desired, forbidden))
        m_neededUnit = previous;
    if (int(m_neededUnit) == -1 || wasReady != m_isReady)
        m_neededUnit = production.GetBestUnitWith(desired, forbidden, PlayerTypes{enemy ? enemy->GetID() : -1});
    return int(strength);
}

// XP2 pending 0x215ef50
bool OperationTeam::ChooseForRecruiting(std::vector<GameCore::Unit::Instance *> & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName) {
    /* XP2 assembly
    0x215ef50: push   rbp
    0x215ef51: push   r15
    0x215ef53: push   r14
    0x215ef55: push   r13
    0x215ef57: push   r12
    0x215ef59: push   rbx
    0x215ef5a: sub    rsp,0x78
    0x215ef5e: mov    ebp,r9d
    0x215ef61: mov    DWORD PTR [rsp+0x4],r8d
    0x215ef66: mov    r15,rcx
    0x215ef69: mov    r13,rdx
    0x215ef6c: mov    r12,rsi
    0x215ef6f: mov    r14,rdi
    0x215ef72: cmp    QWORD PTR [r14+0x8],0x0
    0x215ef77: je     215f1ea
    0x215ef7d: lea    rdi,[r14+0x18]
    0x215ef81: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef86: lea    rbx,[rsp+0x30]
    0x215ef8b: mov    rdi,rbx
    0x215ef8e: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215ef93: mov    rdi,r12
    0x215ef96: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ef9b: mov    esi,eax
    0x215ef9d: mov    rdi,rbx
    0x215efa0: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215efa5: test   ebp,ebp
    0x215efa7: jle    215f049
    0x215efad: mov    QWORD PTR [rsp+0x48],r13
    0x215efb2: mov    QWORD PTR [rsp+0x50],r15
    0x215efb7: lea    rax,[r14+0xf0]
    0x215efbe: lea    rsi,[r14+0xe8]
    0x215efc5: cmp    BYTE PTR [rsp+0x4],0x0
    0x215efca: cmovne rsi,rax
    0x215efce: lea    rdi,[rsp+0x28]
    0x215efd3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215efd8: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215efdd: mov    QWORD PTR [rsp+0x58],rax
    0x215efe2: mov    rdi,r12
    0x215efe5: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215efea: mov    rbx,rax
    0x215efed: mov    rdi,r12
    0x215eff0: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215eff5: mov    r15,rax
    0x215eff8: lea    r13,[rsp+0x60]
    0x215effd: lea    rsi,[rsp+0x28]
    0x215f002: mov    rdi,r13
    0x215f005: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215f00a: lea    rax,[rsp+0x58]
    0x215f00f: mov    QWORD PTR [rsp+0x68],rax
    0x215f014: mov    DWORD PTR [rsp+0x70],ebp
    0x215f018: mov    rdi,rbx
    0x215f01b: mov    rsi,r15
    0x215f01e: mov    rdx,r13
    0x215f021: call   215f220 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_7)>
    0x215f026: mov    rbx,rax
    0x215f029: mov    rdi,r12
    0x215f02c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f031: mov    rdi,r12
    0x215f034: mov    rsi,rbx
    0x215f037: mov    rdx,rax
    0x215f03a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f03f: mov    r15,QWORD PTR [rsp+0x50]
    0x215f044: mov    r13,QWORD PTR [rsp+0x48]
    0x215f049: mov    rbx,QWORD PTR [r14]
    0x215f04c: test   rbx,rbx
    0x215f04f: je     215f149
    0x215f055: mov    rdi,r12
    0x215f058: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f05d: mov    rbp,rax
    0x215f060: mov    rdi,r12
    0x215f063: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f068: mov    rdi,rbp
    0x215f06b: mov    rsi,rax
    0x215f06e: mov    rdx,rbx
    0x215f071: call   215f2b0 <GameCore::Unit::Instance** std::__1::remove_if<GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8>(GameCore::Unit::Instance**, GameCore::Unit::Instance**, GameCore::AI::Operation::OperationTeam::ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, GameCore::Player::Instance const*, bool, int, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_8)>
    0x215f076: mov    rbx,rax
    0x215f079: mov    rdi,r12
    0x215f07c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f081: mov    rdi,r12
    0x215f084: mov    rsi,rbx
    0x215f087: mov    rdx,rax
    0x215f08a: call   1ed1ff0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**, GameCore::Unit::Instance**)@plt>
    0x215f08f: cmp    QWORD PTR [r14],0x0
    0x215f093: je     215f149
    0x215f099: mov    rcx,QWORD PTR [rsp+0xb0]
    0x215f0a1: lea    rdx,[rsp+0x30]
    0x215f0a6: mov    rdi,r14
    0x215f0a9: mov    rsi,r12
    0x215f0ac: call   1f9d1a0 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f0b1: or     al,BYTE PTR [rsp+0x4]
    0x215f0b5: cmp    al,0x1
    0x215f0b7: jne    215f149
    0x215f0bd: mov    rdi,QWORD PTR [r14]
    0x215f0c0: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x215f0c5: mov    rbp,rax
    0x215f0c8: mov    rax,QWORD PTR [r14+0x8]
    0x215f0cc: lea    rcx,[rax+0xc]
    0x215f0d0: add    rax,0x8
    0x215f0d4: cmp    BYTE PTR [rsp+0x4],0x0
    0x215f0d9: cmovne rax,rcx
    0x215f0dd: movss  xmm0,DWORD PTR [rax]
    0x215f0e1: lea    rdi,[rsp+0x20]
    0x215f0e6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215f0eb: lea    rdi,[rsp+0x18]
    0x215f0f0: xor    esi,esi
    0x215f0f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215f0f7: lea    rdi,[rsp+0x28]
    0x215f0fc: lea    rdx,[rsp+0x20]
    0x215f101: lea    r8,[rsp+0x18]
    0x215f106: mov    rsi,rbp
    0x215f109: mov    rcx,r15
    0x215f10c: call   1e71c40 <GameCore::AI::Military::GetOperationAdvantage(FixedPointT<8u>, GameCore::Player::Instance const*, FixedPointT<8u>) const@plt>
    0x215f111: mov    rdi,r13
    0x215f114: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215f119: mov    ebx,eax
    0x215f11b: lea    rdi,[rsp+0x10]
    0x215f120: lea    rsi,[rsp+0x28]
    0x215f125: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f12a: lea    rdx,[rsp+0x30]
    0x215f12f: lea    r8,[rsp+0x10]
    0x215f134: mov    rdi,r14
    0x215f137: mov    rsi,r12
    0x215f13a: mov    ecx,ebx
    0x215f13c: mov    r9,QWORD PTR [rsp+0xb0]
    0x215f144: call   1ee36a0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x215f149: lea    rsi,[rsp+0x30]
    0x215f14e: mov    rdi,r12
    0x215f151: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x215f156: lea    rbx,[rsp+0x30]
    0x215f15b: mov    rdi,rbx
    0x215f15e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f163: mov    rbp,rax
    0x215f166: mov    rdi,rbx
    0x215f169: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f16e: mov    rbx,rax
    0x215f171: cmp    rbp,rbx
    0x215f174: je     215f195
    0x215f176: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f180: mov    rsi,QWORD PTR [rbp+0x0]
    0x215f184: mov    rdi,r14
    0x215f187: call   1f65f40 <GameCore::AI::Operation::OperationTeam::AssignToTeam(GameCore::Unit::Instance*)@plt>
    0x215f18c: add    rbp,0x8
    0x215f190: cmp    rbx,rbp
    0x215f193: jne    215f180
    0x215f195: lea    rdi,[rsp+0x30]
    0x215f19a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f19f: test   eax,eax
    0x215f1a1: je     215f1ce
    0x215f1a3: lea    rdi,[rsp+0x8]
    0x215f1a8: mov    rsi,r13
    0x215f1ab: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x215f1b0: lea    rdx,[rsp+0x8]
    0x215f1b5: mov    esi,0xffffffff
    0x215f1ba: mov    r8d,0x1
    0x215f1c0: xor    r9d,r9d
    0x215f1c3: mov    rdi,r14
    0x215f1c6: mov    rcx,r15
    0x215f1c9: call   1f765b0 <GameCore::AI::Operation::OperationTeam::UpdateUnits(unsigned int, FixedPointT<8u>, GameCore::Player::Instance const*, bool, bool)@plt>
    0x215f1ce: lea    rbp,[rsp+0x30]
    0x215f1d3: mov    rdi,rbp
    0x215f1d6: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f1db: test   eax,eax
    0x215f1dd: setne  bl
    0x215f1e0: mov    rdi,rbp
    0x215f1e3: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f1e8: jmp    215f1ec
    0x215f1ea: xor    ebx,ebx
    0x215f1ec: mov    eax,ebx
    0x215f1ee: add    rsp,0x78
    0x215f1f2: pop    rbx
    0x215f1f3: pop    r12
    0x215f1f5: pop    r13
    0x215f1f7: pop    r14
    0x215f1f9: pop    r15
    0x215f1fb: pop    rbp
    0x215f1fc: ret
    0x215f1fd: jmp    215f207
    0x215f1ff: jmp    215f207
    0x215f201: jmp    215f207
    0x215f203: jmp    215f207
    0x215f205: jmp    215f207
    0x215f207: mov    rbx,rax
    0x215f20a: lea    rdi,[rsp+0x30]
    0x215f20f: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f214: mov    rdi,rbx
    0x215f217: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215ef50);
}

// XP2 pending 0x215f340
bool OperationTeam::RecruitToMinimums(std::vector<GameCore::Unit::Instance *> & recruitFrom, std::vector<GameCore::Unit::Instance *> & desiredUnits, const String::Basic & opName) {
    /* XP2 assembly
    0x215f340: push   rbp
    0x215f341: push   r15
    0x215f343: push   r14
    0x215f345: push   r13
    0x215f347: push   r12
    0x215f349: push   rbx
    0x215f34a: sub    rsp,0xa8
    0x215f351: mov    QWORD PTR [rsp+0x58],rcx
    0x215f356: mov    r15,rdx
    0x215f359: mov    rbp,rsi
    0x215f35c: mov    r13,rdi
    0x215f35f: mov    rdi,rbp
    0x215f362: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f367: test   eax,eax
    0x215f369: je     215f888
    0x215f36f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215f374: mov    rcx,QWORD PTR [rax]
    0x215f377: mov    esi,0x52137a3f
    0x215f37c: mov    rdi,rax
    0x215f37f: call   QWORD PTR [rcx+0x48]
    0x215f382: mov    r14,rax
    0x215f385: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215f38a: mov    QWORD PTR [rsp+0x98],rax
    0x215f392: lea    rdi,[r13+0x18]
    0x215f396: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f39b: mov    QWORD PTR [rsp+0x38],rax
    0x215f3a0: mov    rdi,r15
    0x215f3a3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3a8: mov    ebx,eax
    0x215f3aa: mov    rdi,rbp
    0x215f3ad: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3b2: lea    esi,[rax+rbx*1]
    0x215f3b5: mov    rdi,r15
    0x215f3b8: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f3bd: lea    rdi,[r13+0x30]
    0x215f3c1: mov    QWORD PTR [rsp+0x30],rdi
    0x215f3c6: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3cb: mov    ebx,eax
    0x215f3cd: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3d1: add    rdi,0x18
    0x215f3d5: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3da: cmp    ebx,eax
    0x215f3dc: je     215f404
    0x215f3de: mov    rdi,QWORD PTR [r13+0x8]
    0x215f3e2: add    rdi,0x18
    0x215f3e6: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f3eb: mov    DWORD PTR [rsp+0x70],0x0
    0x215f3f3: lea    rdx,[rsp+0x70]
    0x215f3f8: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f3fd: mov    esi,eax
    0x215f3ff: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x215f404: mov    QWORD PTR [rsp+0x28],r15
    0x215f409: mov    QWORD PTR [rsp+0x40],rbp
    0x215f40e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f412: add    rdi,0x18
    0x215f416: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f41b: test   eax,eax
    0x215f41d: mov    QWORD PTR [rsp+0x48],r13
    0x215f422: mov    QWORD PTR [rsp+0x18],r14
    0x215f427: je     215f891
    0x215f42d: mov    rax,QWORD PTR [rsp+0x38]
    0x215f432: cvtsi2ss xmm0,eax
    0x215f436: movss  DWORD PTR [rsp+0x50],xmm0
    0x215f43c: lea    rax,[r13+0xe8]
    0x215f443: mov    QWORD PTR [rsp+0x90],rax
    0x215f44b: mov    al,0x1
    0x215f44d: mov    DWORD PTR [rsp+0xc],eax
    0x215f451: xor    ebp,ebp
    0x215f453: lea    r12,[rsp+0x88]
    0x215f45b: mov    rdi,QWORD PTR [r13+0x8]
    0x215f45f: add    rdi,0x18
    0x215f463: mov    rsi,rbp
    0x215f466: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f46b: mov    rbx,rax
    0x215f46e: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f473: mov    rsi,rbp
    0x215f476: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f47b: mov    r15d,DWORD PTR [rax]
    0x215f47e: mov    QWORD PTR [rsp+0x60],rbx
    0x215f483: mov    eax,DWORD PTR [rbx+0x8]
    0x215f486: cmp    eax,r15d
    0x215f489: jg     215f4d0
    0x215f48b: xorps  xmm0,xmm0
    0x215f48e: cvtsi2ss xmm0,r15d
    0x215f493: movss  DWORD PTR [rsp],xmm0
    0x215f498: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f49d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4a2: add    eax,DWORD PTR [rsp+0x38]
    0x215f4a6: xorps  xmm1,xmm1
    0x215f4a9: cvtsi2ss xmm1,rax
    0x215f4ae: mov    rax,QWORD PTR [rsp+0x60]
    0x215f4b3: movss  xmm0,DWORD PTR [rax+0x10]
    0x215f4b8: mulss  xmm1,xmm0
    0x215f4bc: ucomiss xmm1,DWORD PTR [rsp]
    0x215f4c0: jbe    215f86a
    0x215f4c6: mulss  xmm0,DWORD PTR [rsp+0x50]
    0x215f4cc: cvttss2si eax,xmm0
    0x215f4d0: mov    DWORD PTR [rsp],r15d
    0x215f4d4: mov    QWORD PTR [rsp+0x10],rax
    0x215f4d9: mov    QWORD PTR [rsp+0x20],rbp
    0x215f4de: lea    rbx,[rsp+0x70]
    0x215f4e3: mov    rdi,rbx
    0x215f4e6: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215f4eb: mov    r15,QWORD PTR [rsp+0x40]
    0x215f4f0: mov    rdi,r15
    0x215f4f3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f4f8: mov    esi,eax
    0x215f4fa: mov    rdi,rbx
    0x215f4fd: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215f502: mov    rax,QWORD PTR [rsp+0x10]
    0x215f507: sub    eax,DWORD PTR [rsp]
    0x215f50a: mov    QWORD PTR [rsp+0x10],rax
    0x215f50f: mov    rdi,r15
    0x215f512: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f517: mov    rbp,rax
    0x215f51a: mov    rdi,r15
    0x215f51d: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f522: mov    QWORD PTR [rsp+0xa0],rax
    0x215f52a: cmp    rbp,rax
    0x215f52d: je     215f737
    0x215f533: mov    rax,QWORD PTR [rsp+0x38]
    0x215f538: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f53d: lea    eax,[rcx+rax*1]
    0x215f540: xorps  xmm0,xmm0
    0x215f543: cvtsi2ss xmm0,rax
    0x215f548: movss  DWORD PTR [rsp+0x54],xmm0
    0x215f54e: xchg   ax,ax
    0x215f550: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f555: mov    rbx,rax
    0x215f558: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f55c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f561: mov    rdi,rbx
    0x215f564: mov    esi,eax
    0x215f566: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f56b: mov    rdi,rax
    0x215f56e: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215f573: mov    r14,rax
    0x215f576: mov    rdi,r14
    0x215f579: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f57e: mov    rbx,rax
    0x215f581: mov    QWORD PTR [rsp],r14
    0x215f585: mov    rdi,r14
    0x215f588: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f58d: mov    r14,rax
    0x215f590: mov    rax,QWORD PTR [rsp+0x60]
    0x215f595: mov    QWORD PTR [rsp+0x88],rax
    0x215f59d: cmp    rbx,r14
    0x215f5a0: mov    QWORD PTR [rsp+0x68],rbp
    0x215f5a5: je     215f71b
    0x215f5ab: xor    ebp,ebp
    0x215f5ad: nop    DWORD PTR [rax]
    0x215f5b0: mov    rdi,r12
    0x215f5b3: mov    rsi,rbx
    0x215f5b6: call   2164570 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_11::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f5bb: movzx  eax,al
    0x215f5be: add    rbp,rax
    0x215f5c1: add    rbx,0x8
    0x215f5c5: cmp    r14,rbx
    0x215f5c8: jne    215f5b0
    0x215f5ca: test   rbp,rbp
    0x215f5cd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f5d2: je     215f71b
    0x215f5d8: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5dc: add    rdi,0x18
    0x215f5e0: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f5e5: test   eax,eax
    0x215f5e7: je     215f70c
    0x215f5ed: xor    r14d,r14d
    0x215f5f0: cmp    rbx,r14
    0x215f5f3: je     215f6f0
    0x215f5f9: mov    rdi,QWORD PTR [r13+0x8]
    0x215f5fd: add    rdi,0x18
    0x215f601: mov    rsi,r14
    0x215f604: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215f609: mov    r15,rax
    0x215f60c: mov    rbp,QWORD PTR [rsp]
    0x215f610: mov    rdi,rbp
    0x215f613: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215f618: mov    rbx,rax
    0x215f61b: mov    rdi,rbp
    0x215f61e: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215f623: mov    rbp,rax
    0x215f626: mov    QWORD PTR [rsp+0x88],r15
    0x215f62e: cmp    rbx,rbp
    0x215f631: je     215f6d0
    0x215f637: xor    r13d,r13d
    0x215f63a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f640: mov    rdi,r12
    0x215f643: mov    rsi,rbx
    0x215f646: call   2164590 <GameCore::AI::Operation::OperationTeam::RecruitToMinimums(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_12::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215f64b: movzx  eax,al
    0x215f64e: add    r13,rax
    0x215f651: add    rbx,0x8
    0x215f655: cmp    rbp,rbx
    0x215f658: jne    215f640
    0x215f65a: test   r13,r13
    0x215f65d: mov    r13,QWORD PTR [rsp+0x48]
    0x215f662: je     215f6d0
    0x215f664: cmp    DWORD PTR [r15+0xc],0x0
    0x215f669: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f66e: js     215f689
    0x215f670: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f675: mov    rsi,r14
    0x215f678: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f67d: mov    eax,DWORD PTR [rax]
    0x215f67f: cmp    eax,DWORD PTR [r15+0xc]
    0x215f683: jge    215f71b
    0x215f689: movss  xmm0,DWORD PTR [r15+0x14]
    0x215f68f: ucomiss xmm0,DWORD PTR [rip+0xc9e4ea]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f696: jb     215f6f0
    0x215f698: mov    rdi,QWORD PTR [rsp+0x30]
    0x215f69d: mov    rsi,r14
    0x215f6a0: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215f6a5: mov    eax,DWORD PTR [rax]
    0x215f6a7: add    eax,DWORD PTR [rsp+0x10]
    0x215f6ab: xorps  xmm0,xmm0
    0x215f6ae: cvtsi2ss xmm0,rax
    0x215f6b3: movss  xmm1,DWORD PTR [r15+0x14]
    0x215f6b9: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215f6bf: ucomiss xmm0,xmm1
    0x215f6c2: jbe    215f6f0
    0x215f6c4: jmp    215f71b
    0x215f6c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x215f6d0: movss  xmm0,DWORD PTR [r15+0x10]
    0x215f6d6: ucomiss xmm0,DWORD PTR [rip+0xc9e4a3]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215f6dd: mov    rbx,QWORD PTR [rsp+0x20]
    0x215f6e2: jbe    215f6f0
    0x215f6e4: ucomiss xmm0,DWORD PTR [rip+0xc9b581]        # 2dfac6c <_fini+0xc98>
    0x215f6eb: jne    215f6f0
    0x215f6ed: jnp    215f71b
    0x215f6ef: nop
    0x215f6f0: add    r14,0x1
    0x215f6f4: mov    rdi,QWORD PTR [r13+0x8]
    0x215f6f8: add    rdi,0x18
    0x215f6fc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f701: mov    eax,eax
    0x215f703: cmp    r14,rax
    0x215f706: jb     215f5f0
    0x215f70c: lea    rdi,[rsp+0x70]
    0x215f711: mov    rsi,QWORD PTR [rsp+0x68]
    0x215f716: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f71b: mov    rbp,QWORD PTR [rsp+0x68]
    0x215f720: add    rbp,0x8
    0x215f724: cmp    rbp,QWORD PTR [rsp+0xa0]
    0x215f72c: mov    r14,QWORD PTR [rsp+0x18]
    0x215f731: jne    215f550
    0x215f737: lea    rbx,[rsp+0x70]
    0x215f73c: mov    rdi,rbx
    0x215f73f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f744: mov    rcx,QWORD PTR [rsp+0x10]
    0x215f749: cmp    eax,ecx
    0x215f74b: mov    rax,rcx
    0x215f74e: jbe    215f822
    0x215f754: test   eax,eax
    0x215f756: je     215f85b
    0x215f75c: xor    ebp,ebp
    0x215f75e: mov    rdi,rbx
    0x215f761: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f766: mov    r14,rax
    0x215f769: mov    rdi,rbx
    0x215f76c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f771: mov    rdi,rbx
    0x215f774: mov    rbx,rax
    0x215f777: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f77c: cmp    rbx,rax
    0x215f77f: mov    DWORD PTR [rsp],ebp
    0x215f782: je     215f7e6
    0x215f784: mov    r13d,0xffffffff
    0x215f78a: nop    WORD PTR [rax+rax*1+0x0]
    0x215f790: mov    rdi,QWORD PTR [rbx]
    0x215f793: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215f798: mov    rdi,QWORD PTR [rsp+0x98]
    0x215f7a0: mov    rsi,rax
    0x215f7a3: mov    rdx,QWORD PTR [rsp+0x90]
    0x215f7ab: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215f7b0: mov    ebp,eax
    0x215f7b2: test   r13d,r13d
    0x215f7b5: sets   al
    0x215f7b8: cmp    ebp,r13d
    0x215f7bb: setl   cl
    0x215f7be: or     cl,al
    0x215f7c0: mov    r15,rbx
    0x215f7c3: jne    215f7cb
    0x215f7c5: mov    ebp,r13d
    0x215f7c8: mov    r15,r14
    0x215f7cb: add    rbx,0x8
    0x215f7cf: lea    rdi,[rsp+0x70]
    0x215f7d4: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f7d9: mov    r14,r15
    0x215f7dc: mov    r13d,ebp
    0x215f7df: cmp    rbx,rax
    0x215f7e2: jne    215f790
    0x215f7e4: jmp    215f7e9
    0x215f7e6: mov    r15,r14
    0x215f7e9: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f7ee: mov    rsi,r15
    0x215f7f1: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215f7f6: mov    r13,QWORD PTR [rsp+0x48]
    0x215f7fb: lea    rbx,[rsp+0x70]
    0x215f800: mov    rdi,rbx
    0x215f803: mov    rsi,r15
    0x215f806: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f80b: mov    ebp,DWORD PTR [rsp]
    0x215f80e: add    ebp,0x1
    0x215f811: cmp    ebp,DWORD PTR [rsp+0x10]
    0x215f815: jb     215f75e
    0x215f81b: mov    r14,QWORD PTR [rsp+0x18]
    0x215f820: jmp    215f85b
    0x215f822: mov    rdi,rbx
    0x215f825: mov    rbp,rax
    0x215f828: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f82d: cmp    eax,ebp
    0x215f82f: jae    215f839
    0x215f831: mov    DWORD PTR [rsp+0xc],0x0
    0x215f839: mov    rdi,rbx
    0x215f83c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f841: mov    rdi,rbx
    0x215f844: mov    rbx,rax
    0x215f847: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f84c: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f851: mov    rsi,rbx
    0x215f854: mov    edx,eax
    0x215f856: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x215f85b: lea    rdi,[rsp+0x70]
    0x215f860: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215f865: mov    rbp,QWORD PTR [rsp+0x20]
    0x215f86a: add    rbp,0x1
    0x215f86e: mov    rdi,QWORD PTR [r13+0x8]
    0x215f872: add    rdi,0x18
    0x215f876: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f87b: mov    eax,eax
    0x215f87d: cmp    rbp,rax
    0x215f880: jb     215f45b
    0x215f886: jmp    215f897
    0x215f888: mov    al,BYTE PTR [r13+0x10]
    0x215f88c: jmp    215fa09
    0x215f891: mov    al,0x1
    0x215f893: mov    DWORD PTR [rsp+0xc],eax
    0x215f897: mov    rdi,QWORD PTR [rsp+0x28]
    0x215f89c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215f8a1: test   r14,r14
    0x215f8a4: mov    r12,QWORD PTR [rsp+0x40]
    0x215f8a9: je     215f8fc
    0x215f8ab: test   eax,eax
    0x215f8ad: jne    215f8fc
    0x215f8af: mov    rax,QWORD PTR [r14]
    0x215f8b2: mov    r15,QWORD PTR [rax+0x10]
    0x215f8b6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f8bb: mov    rdi,rax
    0x215f8be: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f8c3: mov    r14d,eax
    0x215f8c6: mov    rdi,QWORD PTR [r13+0x0]
    0x215f8ca: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f8cf: mov    ebp,eax
    0x215f8d1: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f8d6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f8db: mov    rbx,rax
    0x215f8de: lea    rsi,[rip+0xccce53]        # 2e2c738 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x2d8>
    0x215f8e5: xor    eax,eax
    0x215f8e7: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f8ec: mov    edx,r14d
    0x215f8ef: mov    r14,QWORD PTR [rsp+0x18]
    0x215f8f4: mov    ecx,ebp
    0x215f8f6: mov    r8,rbx
    0x215f8f9: call   r15
    0x215f8fc: mov    rbx,QWORD PTR [rsp+0x28]
    0x215f901: mov    rdi,rbx
    0x215f904: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f909: mov    rbp,rax
    0x215f90c: mov    rdi,rbx
    0x215f90f: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f914: mov    QWORD PTR [rsp+0x20],rax
    0x215f919: cmp    rbp,rax
    0x215f91c: je     215fa03
    0x215f922: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215f930: mov    rdi,r12
    0x215f933: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215f938: mov    rbx,rax
    0x215f93b: jmp    215f944
    0x215f93d: nop    DWORD PTR [rax]
    0x215f940: add    rbx,0x8
    0x215f944: mov    rdi,r12
    0x215f947: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215f94c: cmp    rbx,rax
    0x215f94f: je     215f965
    0x215f951: mov    rax,QWORD PTR [rbx]
    0x215f954: cmp    rax,QWORD PTR [rbp+0x0]
    0x215f958: jne    215f940
    0x215f95a: mov    rdi,r12
    0x215f95d: mov    rsi,rbx
    0x215f960: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215f965: test   r14,r14
    0x215f968: je     215f9f4
    0x215f96e: mov    rax,QWORD PTR [r14]
    0x215f971: mov    rax,QWORD PTR [rax+0x10]
    0x215f975: mov    QWORD PTR [rsp],rax
    0x215f979: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215f97e: mov    rdi,rax
    0x215f981: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215f986: mov    r15d,eax
    0x215f989: mov    rdi,QWORD PTR [r13+0x0]
    0x215f98d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215f992: mov    r13d,eax
    0x215f995: mov    rdi,QWORD PTR [rsp+0x58]
    0x215f99a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x215f99f: mov    r14,rax
    0x215f9a2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215f9a7: mov    r12,rax
    0x215f9aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x215f9ae: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215f9b3: mov    rdi,r12
    0x215f9b6: mov    r12,QWORD PTR [rsp+0x40]
    0x215f9bb: mov    esi,eax
    0x215f9bd: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215f9c2: mov    rdi,rax
    0x215f9c5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x215f9ca: mov    rbx,rax
    0x215f9cd: xor    eax,eax
    0x215f9cf: mov    rdi,QWORD PTR [rsp+0x18]
    0x215f9d4: lea    rsi,[rip+0xcccd8c]        # 2e2c767 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x307>
    0x215f9db: mov    edx,r15d
    0x215f9de: mov    ecx,r13d
    0x215f9e1: mov    r13,QWORD PTR [rsp+0x48]
    0x215f9e6: mov    r8,r14
    0x215f9e9: mov    r14,QWORD PTR [rsp+0x18]
    0x215f9ee: mov    r9,rbx
    0x215f9f1: call   QWORD PTR [rsp]
    0x215f9f4: add    rbp,0x8
    0x215f9f8: cmp    rbp,QWORD PTR [rsp+0x20]
    0x215f9fd: jne    215f930
    0x215fa03: mov    eax,DWORD PTR [rsp+0xc]
    0x215fa07: and    al,0x1
    0x215fa09: add    rsp,0xa8
    0x215fa10: pop    rbx
    0x215fa11: pop    r12
    0x215fa13: pop    r13
    0x215fa15: pop    r14
    0x215fa17: pop    r15
    0x215fa19: pop    rbp
    0x215fa1a: ret
    0x215fa1b: jmp    215fa23
    0x215fa1d: jmp    215fa23
    0x215fa1f: jmp    215fa23
    0x215fa21: jmp    215fa23
    0x215fa23: mov    rbx,rax
    0x215fa26: lea    rdi,[rsp+0x70]
    0x215fa2b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x215fa30: mov    rdi,rbx
    0x215fa33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215f340);
}

// XP2 pending 0x215fa40
bool OperationTeam::RecruitToStrength(std::vector<GameCore::Unit::Instance *> & recruitFrom, std::vector<GameCore::Unit::Instance *> & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName) {
    /* XP2 assembly
    0x215fa40: push   rbp
    0x215fa41: push   r15
    0x215fa43: push   r14
    0x215fa45: push   r13
    0x215fa47: push   r12
    0x215fa49: push   rbx
    0x215fa4a: sub    rsp,0xa8
    0x215fa51: mov    QWORD PTR [rsp+0x60],r9
    0x215fa56: mov    r14,r8
    0x215fa59: mov    r15d,ecx
    0x215fa5c: mov    QWORD PTR [rsp+0x40],rdx
    0x215fa61: mov    r12,rsi
    0x215fa64: mov    QWORD PTR [rsp+0x10],rdi
    0x215fa69: lea    rbx,[rsp+0x88]
    0x215fa71: mov    rdi,rbx
    0x215fa74: mov    esi,r15d
    0x215fa77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fa7c: lea    rbp,[rsp+0xa0]
    0x215fa84: mov    rdi,rbp
    0x215fa87: mov    rsi,r14
    0x215fa8a: mov    rdx,rbx
    0x215fa8d: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215fa92: lea    rbx,[rsp+0x38]
    0x215fa97: xorps  xmm0,xmm0
    0x215fa9a: mov    rdi,rbx
    0x215fa9d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x215faa2: mov    rdi,rbp
    0x215faa5: mov    rsi,rbx
    0x215faa8: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x215faad: test   al,al
    0x215faaf: jne    215fe5b
    0x215fab5: mov    QWORD PTR [rsp+0x58],r12
    0x215faba: mov    rdi,r12
    0x215fabd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fac2: test   eax,eax
    0x215fac4: je     215fe5b
    0x215faca: mov    DWORD PTR [rsp+0x18],r15d
    0x215facf: mov    QWORD PTR [rsp+0x48],r14
    0x215fad4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x215fad9: mov    rcx,QWORD PTR [rax]
    0x215fadc: mov    esi,0x52137a3f
    0x215fae1: mov    rdi,rax
    0x215fae4: call   QWORD PTR [rcx+0x48]
    0x215fae7: mov    QWORD PTR [rsp+0x30],rax
    0x215faec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215faf1: mov    QWORD PTR [rsp+0x78],rax
    0x215faf6: mov    rax,QWORD PTR [rsp+0x10]
    0x215fafb: lea    rbp,[rax+0x18]
    0x215faff: mov    rdi,rbp
    0x215fb02: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb07: mov    QWORD PTR [rsp+0x20],rax
    0x215fb0c: mov    rdi,QWORD PTR [rsp+0x40]
    0x215fb11: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fb16: mov    r15d,eax
    0x215fb19: mov    rdi,rbp
    0x215fb1c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fb21: mov    rbx,rax
    0x215fb24: mov    rdi,rbp
    0x215fb27: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fb2c: mov    r14,rax
    0x215fb2f: xor    r12d,r12d
    0x215fb32: cmp    rbx,r14
    0x215fb35: je     215fb9c
    0x215fb37: nop    WORD PTR [rax+rax*1+0x0]
    0x215fb40: mov    r13d,r12d
    0x215fb43: mov    ebp,DWORD PTR [rbx]
    0x215fb45: mov    rax,QWORD PTR [rsp+0x10]
    0x215fb4a: mov    rdi,QWORD PTR [rax]
    0x215fb4d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x215fb52: mov    rdi,rax
    0x215fb55: mov    esi,ebp
    0x215fb57: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x215fb5c: mov    r12,rax
    0x215fb5f: test   r12,r12
    0x215fb62: je     215fb90
    0x215fb64: xor    esi,esi
    0x215fb66: mov    rdi,r12
    0x215fb69: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fb6e: mov    ebp,eax
    0x215fb70: mov    rdi,r12
    0x215fb73: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fb78: cmp    ebp,eax
    0x215fb7a: cmovl  ebp,eax
    0x215fb7d: mov    r12d,r13d
    0x215fb80: add    r12d,ebp
    0x215fb83: jmp    215fb93
    0x215fb85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fb90: mov    r12d,r13d
    0x215fb93: add    rbx,0x4
    0x215fb97: cmp    r14,rbx
    0x215fb9a: jne    215fb40
    0x215fb9c: mov    rbp,QWORD PTR [rsp+0x40]
    0x215fba1: mov    rdi,rbp
    0x215fba4: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fba9: mov    rbx,rax
    0x215fbac: mov    rdi,rbp
    0x215fbaf: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fbb4: mov    r14,rax
    0x215fbb7: cmp    rbx,r14
    0x215fbba: je     215fbe5
    0x215fbbc: nop    DWORD PTR [rax+0x0]
    0x215fbc0: mov    rdi,QWORD PTR [rbx]
    0x215fbc3: xor    esi,esi
    0x215fbc5: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215fbca: mov    ebp,eax
    0x215fbcc: mov    rdi,QWORD PTR [rbx]
    0x215fbcf: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215fbd4: cmp    ebp,eax
    0x215fbd6: cmovl  ebp,eax
    0x215fbd9: add    r12d,ebp
    0x215fbdc: add    rbx,0x8
    0x215fbe0: cmp    r14,rbx
    0x215fbe3: jne    215fbc0
    0x215fbe5: lea    rbx,[rsp+0x88]
    0x215fbed: mov    rdi,rbx
    0x215fbf0: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x215fbf5: mov    rbp,QWORD PTR [rsp+0x58]
    0x215fbfa: mov    rdi,rbp
    0x215fbfd: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fc02: mov    esi,eax
    0x215fc04: mov    rdi,rbx
    0x215fc07: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x215fc0c: mov    rdi,rbp
    0x215fc0f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fc14: mov    rbx,rax
    0x215fc17: mov    rdi,rbp
    0x215fc1a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fc1f: mov    QWORD PTR [rsp+0x8],rbx
    0x215fc24: mov    QWORD PTR [rsp+0x80],rax
    0x215fc2c: cmp    rbx,rax
    0x215fc2f: mov    rax,QWORD PTR [rsp+0x10]
    0x215fc34: je     215fe31
    0x215fc3a: lea    rax,[rax+0x30]
    0x215fc3e: mov    QWORD PTR [rsp+0x68],rax
    0x215fc43: mov    rax,QWORD PTR [rsp+0x20]
    0x215fc48: lea    eax,[rax+r15*1]
    0x215fc4c: add    eax,0x1
    0x215fc4f: cvtsi2ss xmm0,rax
    0x215fc54: movss  DWORD PTR [rsp+0x54],xmm0
    0x215fc5a: lea    r13,[rsp+0x38]
    0x215fc5f: mov    DWORD PTR [rsp+0x1c],r12d
    0x215fc64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fc70: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x215fc75: mov    rbx,rax
    0x215fc78: mov    rbp,QWORD PTR [rsp+0x8]
    0x215fc7d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fc81: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215fc86: mov    rdi,rbx
    0x215fc89: mov    esi,eax
    0x215fc8b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x215fc90: mov    rdi,rax
    0x215fc93: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x215fc98: mov    QWORD PTR [rsp+0x20],rax
    0x215fc9d: mov    rdi,QWORD PTR [rbp+0x0]
    0x215fca1: test   rdi,rdi
    0x215fca4: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fca9: je     215fe10
    0x215fcaf: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x215fcb4: test   al,al
    0x215fcb6: jne    215fe10
    0x215fcbc: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fcc0: add    rdi,0x18
    0x215fcc4: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fcc9: test   eax,eax
    0x215fccb: je     215fe10
    0x215fcd1: xor    r15d,r15d
    0x215fcd4: xor    eax,eax
    0x215fcd6: mov    QWORD PTR [rsp+0x70],rax
    0x215fcdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x215fce0: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fce4: add    rdi,0x18
    0x215fce8: mov    rsi,r15
    0x215fceb: call   1eb8af0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x215fcf0: mov    r12,rax
    0x215fcf3: mov    rbx,QWORD PTR [rsp+0x20]
    0x215fcf8: mov    rdi,rbx
    0x215fcfb: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x215fd00: mov    rbp,rax
    0x215fd03: mov    rdi,rbx
    0x215fd06: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x215fd0b: mov    r14,rax
    0x215fd0e: mov    QWORD PTR [rsp+0x38],r12
    0x215fd13: cmp    rbp,r14
    0x215fd16: je     215fdb0
    0x215fd1c: xor    ebx,ebx
    0x215fd1e: xchg   ax,ax
    0x215fd20: mov    rdi,r13
    0x215fd23: mov    rsi,rbp
    0x215fd26: call   21645b0 <GameCore::AI::Operation::OperationTeam::RecruitToStrength(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >&, int, FixedPointT<8u>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)::$_13::operator()(GameCore::Definition::UnitAiInfo const* const&) const>
    0x215fd2b: movzx  eax,al
    0x215fd2e: add    rbx,rax
    0x215fd31: add    rbp,0x8
    0x215fd35: cmp    r14,rbp
    0x215fd38: jne    215fd20
    0x215fd3a: test   rbx,rbx
    0x215fd3d: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fd42: je     215fdb5
    0x215fd44: cmp    DWORD PTR [r12+0xc],0x0
    0x215fd4a: js     215fd66
    0x215fd4c: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd51: mov    rsi,r15
    0x215fd54: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd59: mov    eax,DWORD PTR [rax]
    0x215fd5b: cmp    eax,DWORD PTR [r12+0xc]
    0x215fd60: jge    215fe10
    0x215fd66: movss  xmm0,DWORD PTR [r12+0x14]
    0x215fd6d: mov    al,0x1
    0x215fd6f: mov    QWORD PTR [rsp+0x70],rax
    0x215fd74: ucomiss xmm0,DWORD PTR [rip+0xc9de05]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fd7b: jb     215fdd0
    0x215fd7d: mov    rdi,QWORD PTR [rsp+0x68]
    0x215fd82: mov    rsi,r15
    0x215fd85: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x215fd8a: mov    eax,DWORD PTR [rax]
    0x215fd8c: add    eax,0x1
    0x215fd8f: xorps  xmm0,xmm0
    0x215fd92: cvtsi2ss xmm0,eax
    0x215fd96: movss  xmm1,DWORD PTR [r12+0x14]
    0x215fd9d: mulss  xmm1,DWORD PTR [rsp+0x54]
    0x215fda3: ucomiss xmm0,xmm1
    0x215fda6: jbe    215fdd0
    0x215fda8: jmp    215fe10
    0x215fdaa: nop    WORD PTR [rax+rax*1+0x0]
    0x215fdb0: mov    rbx,QWORD PTR [rsp+0x10]
    0x215fdb5: movss  xmm0,DWORD PTR [r12+0x10]
    0x215fdbc: ucomiss xmm0,DWORD PTR [rip+0xc9ddbd]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x215fdc3: jbe    215fdd0
    0x215fdc5: ucomiss xmm0,DWORD PTR [rip+0xc9aea0]        # 2dfac6c <_fini+0xc98>
    0x215fdcc: jne    215fdd0
    0x215fdce: jnp    215fe10
    0x215fdd0: add    r15,0x1
    0x215fdd4: mov    rdi,QWORD PTR [rbx+0x8]
    0x215fdd8: add    rdi,0x18
    0x215fddc: call   1eb86b0 <Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fde1: mov    eax,eax
    0x215fde3: cmp    r15,rax
    0x215fde6: jb     215fce0
    0x215fdec: test   BYTE PTR [rsp+0x70],0x1
    0x215fdf1: je     215fe10
    0x215fdf3: lea    rdi,[rsp+0x88]
    0x215fdfb: mov    rsi,QWORD PTR [rsp+0x8]
    0x215fe00: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215fe05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215fe10: mov    rax,QWORD PTR [rsp+0x8]
    0x215fe15: add    rax,0x8
    0x215fe19: mov    QWORD PTR [rsp+0x8],rax
    0x215fe1e: cmp    rax,QWORD PTR [rsp+0x80]
    0x215fe26: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215fe2b: jne    215fc70
    0x215fe31: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x215fe36: mov    rax,QWORD PTR [rsp+0x10]
    0x215fe3b: lea    rax,[rax+0xe8]
    0x215fe42: mov    QWORD PTR [rsp+0x20],rax
    0x215fe47: lea    rbx,[rsp+0x28]
    0x215fe4c: lea    rbp,[rsp+0x38]
    0x215fe51: lea    r13,[rsp+0x88]
    0x215fe59: jmp    215fe8e
    0x215fe5b: mov    bl,0x1
    0x215fe5d: mov    eax,ebx
    0x215fe5f: add    rsp,0xa8
    0x215fe66: pop    rbx
    0x215fe67: pop    r12
    0x215fe69: pop    r13
    0x215fe6b: pop    r14
    0x215fe6d: pop    r15
    0x215fe6f: pop    rbp
    0x215fe70: ret
    0x215fe71: cmp    ebp,ebx
    0x215fe73: cmovl  ebp,ebx
    0x215fe76: add    r12d,ebp
    0x215fe79: mov    rdi,r13
    0x215fe7c: mov    rsi,r14
    0x215fe7f: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x215fe84: lea    rbx,[rsp+0x28]
    0x215fe89: lea    rbp,[rsp+0x38]
    0x215fe8e: mov    rdi,rbx
    0x215fe91: mov    esi,DWORD PTR [rsp+0x18]
    0x215fe95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x215fe9a: mov    rsi,QWORD PTR [rsp+0x48]
    0x215fe9f: mov    rdi,rbp
    0x215fea2: mov    rdx,rbx
    0x215fea5: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x215feaa: mov    rdi,rbp
    0x215fead: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x215feb2: cmp    r12d,eax
    0x215feb5: mov    DWORD PTR [rsp+0x1c],r12d
    0x215feba: jge    215ffb6
    0x215fec0: mov    rdi,r13
    0x215fec3: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215fec8: test   eax,eax
    0x215feca: je     215ffb6
    0x215fed0: mov    rdi,r13
    0x215fed3: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fed8: mov    QWORD PTR [rsp+0x8],rax
    0x215fedd: mov    rdi,r13
    0x215fee0: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x215fee5: mov    r15,rax
    0x215fee8: mov    rdi,r13
    0x215feeb: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215fef0: cmp    r15,rax
    0x215fef3: je     215ff84
    0x215fef9: mov    ebx,0xffffffff
    0x215fefe: xor    r12d,r12d
    0x215ff01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff10: mov    rdi,QWORD PTR [r15]
    0x215ff13: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x215ff18: mov    edi,eax
    0x215ff1a: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x215ff1f: mov    ebp,eax
    0x215ff21: mov    r14,r13
    0x215ff24: cmp    ebp,0xffffffff
    0x215ff27: setne  r13b
    0x215ff2b: mov    rdi,QWORD PTR [r15]
    0x215ff2e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x215ff33: mov    rdi,QWORD PTR [rsp+0x78]
    0x215ff38: mov    rsi,rax
    0x215ff3b: mov    rdx,QWORD PTR [rsp+0x20]
    0x215ff40: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x215ff45: cmp    ebp,0xffffffff
    0x215ff48: je     215ff60
    0x215ff4a: mov    ebx,eax
    0x215ff4c: mov    r12d,r13d
    0x215ff4f: mov    QWORD PTR [rsp+0x8],r15
    0x215ff54: jmp    215ff70
    0x215ff56: cs nop WORD PTR [rax+rax*1+0x0]
    0x215ff60: test   r12b,0x1
    0x215ff64: jne    215ff70
    0x215ff66: test   ebx,ebx
    0x215ff68: js     215ff4a
    0x215ff6a: cmp    eax,ebx
    0x215ff6c: jl     215ff4a
    0x215ff6e: xchg   ax,ax
    0x215ff70: add    r15,0x8
    0x215ff74: mov    r13,r14
    0x215ff77: mov    rdi,r13
    0x215ff7a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x215ff7f: cmp    r15,rax
    0x215ff82: jne    215ff10
    0x215ff84: mov    r14,QWORD PTR [rsp+0x8]
    0x215ff89: mov    rdi,QWORD PTR [r14]
    0x215ff8c: xor    esi,esi
    0x215ff8e: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x215ff93: mov    ebp,eax
    0x215ff95: mov    r12d,DWORD PTR [rsp+0x1c]
    0x215ff9a: mov    rdi,QWORD PTR [r14]
    0x215ff9d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x215ffa2: mov    ebx,eax
    0x215ffa4: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffa9: mov    rsi,r14
    0x215ffac: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x215ffb1: jmp    215fe71
    0x215ffb6: mov    rdi,QWORD PTR [rsp+0x40]
    0x215ffbb: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x215ffc0: cmp    QWORD PTR [rsp+0x30],0x0
    0x215ffc6: je     2160030
    0x215ffc8: test   eax,eax
    0x215ffca: jne    2160030
    0x215ffcc: mov    rax,QWORD PTR [rsp+0x30]
    0x215ffd1: mov    rax,QWORD PTR [rax]
    0x215ffd4: mov    r15,QWORD PTR [rax+0x10]
    0x215ffd8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x215ffdd: mov    rdi,rax
    0x215ffe0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x215ffe5: mov    r14d,eax
    0x215ffe8: mov    rax,QWORD PTR [rsp+0x10]
    0x215ffed: mov    rdi,QWORD PTR [rax]
    0x215fff0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x215fff5: mov    ebp,eax
    0x215fff7: mov    rdi,QWORD PTR [rsp+0x60]
    0x215fffc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2160001: mov    rbx,rax
    0x2160004: mov    rdi,QWORD PTR [rsp+0x48]
    0x2160009: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x216000e: cvtss2sd xmm0,xmm0
    0x2160012: lea    rsi,[rip+0xccc776]        # 2e2c78f <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32f>
    0x2160019: mov    al,0x1
    0x216001b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160020: mov    edx,r14d
    0x2160023: mov    ecx,ebp
    0x2160025: mov    r8,rbx
    0x2160028: mov    r9d,DWORD PTR [rsp+0x18]
    0x216002d: call   r15
    0x2160030: mov    rbx,QWORD PTR [rsp+0x40]
    0x2160035: mov    rdi,rbx
    0x2160038: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x216003d: mov    r14,rax
    0x2160040: mov    rdi,rbx
    0x2160043: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2160048: mov    QWORD PTR [rsp+0x20],rax
    0x216004d: cmp    r14,rax
    0x2160050: je     216014c
    0x2160056: mov    rbx,QWORD PTR [rsp+0x58]
    0x216005b: mov    rdi,rbx
    0x216005e: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2160063: mov    rbp,rax
    0x2160066: jmp    2160074
    0x2160068: nop    DWORD PTR [rax+rax*1+0x0]
    0x2160070: add    rbp,0x8
    0x2160074: mov    rdi,rbx
    0x2160077: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x216007c: cmp    rbp,rax
    0x216007f: je     2160095
    0x2160081: mov    rax,QWORD PTR [rbp+0x0]
    0x2160085: cmp    rax,QWORD PTR [r14]
    0x2160088: jne    2160070
    0x216008a: mov    rdi,rbx
    0x216008d: mov    rsi,rbp
    0x2160090: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x2160095: cmp    QWORD PTR [rsp+0x30],0x0
    0x216009b: je     2160138
    0x21600a1: mov    rax,QWORD PTR [rsp+0x30]
    0x21600a6: mov    rax,QWORD PTR [rax]
    0x21600a9: mov    rbx,QWORD PTR [rax+0x10]
    0x21600ad: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21600b2: mov    rdi,rax
    0x21600b5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21600ba: mov    r12d,eax
    0x21600bd: mov    rax,QWORD PTR [rsp+0x10]
    0x21600c2: mov    rdi,QWORD PTR [rax]
    0x21600c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21600ca: mov    r13d,eax
    0x21600cd: mov    rdi,QWORD PTR [rsp+0x60]
    0x21600d2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21600d7: mov    r15,rax
    0x21600da: mov    rdi,QWORD PTR [rsp+0x48]
    0x21600df: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21600e4: movss  DWORD PTR [rsp+0x8],xmm0
    0x21600ea: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21600ef: mov    rbp,rax
    0x21600f2: mov    rdi,QWORD PTR [r14]
    0x21600f5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21600fa: mov    rdi,rbp
    0x21600fd: mov    esi,eax
    0x21600ff: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2160104: mov    rdi,rax
    0x2160107: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x216010c: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2160112: cvtss2sd xmm0,xmm0
    0x2160116: mov    QWORD PTR [rsp],rax
    0x216011a: mov    al,0x1
    0x216011c: mov    rdi,QWORD PTR [rsp+0x30]
    0x2160121: lea    rsi,[rip+0xccc6ac]        # 2e2c7d4 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x374>
    0x2160128: mov    edx,r12d
    0x216012b: mov    ecx,r13d
    0x216012e: mov    r8,r15
    0x2160131: mov    r9d,DWORD PTR [rsp+0x18]
    0x2160136: call   rbx
    0x2160138: add    r14,0x8
    0x216013c: cmp    r14,QWORD PTR [rsp+0x20]
    0x2160141: mov    r12d,DWORD PTR [rsp+0x1c]
    0x2160146: jne    2160056
    0x216014c: lea    rdi,[rsp+0x28]
    0x2160151: mov    esi,DWORD PTR [rsp+0x18]
    0x2160155: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x216015a: mov    rsi,QWORD PTR [rsp+0x48]
    0x216015f: lea    rdi,[rsp+0x38]
    0x2160164: lea    rdx,[rsp+0x28]
    0x2160169: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x216016e: lea    rdi,[rsp+0x38]
    0x2160173: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2160178: cmp    r12d,eax
    0x216017b: setge  bl
    0x216017e: lea    rdi,[rsp+0x88]
    0x2160186: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x216018b: jmp    215fe5d
    0x2160190: jmp    21601a6
    0x2160192: jmp    21601a6
    0x2160194: jmp    21601a6
    0x2160196: jmp    21601a6
    0x2160198: jmp    21601a6
    0x216019a: jmp    21601a6
    0x216019c: jmp    21601a6
    0x216019e: jmp    21601a6
    0x21601a0: jmp    21601a6
    0x21601a2: jmp    21601a6
    0x21601a4: jmp    21601a6
    0x21601a6: mov    rbx,rax
    0x21601a9: lea    rdi,[rsp+0x88]
    0x21601b1: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21601b6: mov    rdi,rbx
    0x21601b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215fa40);
}

// Linux XP2 RVA 0x21601c0
void OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    if (std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end())
        return;
    m_teamMembers.push_back(unit->GetID());
    m_newTeamMembers.push_back(unit->GetID());
}

// Linux XP2 RVA 0x2160260
bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    return std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end();
}

// Linux XP2 RVA 0x21602d0
void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    std::erase(m_teamMembers, unitId);
}

// XP2 pending 0x2160330
void OperationTeam::LogStatus(int gameTurn, GameCore::PlayerTypes playerId, const char * opName, unsigned int teamNumber) const {
    /* XP2 assembly
    0x2160330: push   rbp
    0x2160331: push   r15
    0x2160333: push   r14
    0x2160335: push   r13
    0x2160337: push   r12
    0x2160339: push   rbx
    0x216033a: sub    rsp,0x28
    0x216033e: mov    r12d,r8d
    0x2160341: mov    r15,rcx
    0x2160344: mov    ebx,edx
    0x2160346: mov    r13d,esi
    0x2160349: mov    rbp,rdi
    0x216034c: mov    edi,ebx
    0x216034e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2160353: mov    r14,rax
    0x2160356: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x216035b: mov    rcx,QWORD PTR [rax]
    0x216035e: mov    esi,0x52137a3f
    0x2160363: mov    rdi,rax
    0x2160366: call   QWORD PTR [rcx+0x48]
    0x2160369: test   rax,rax
    0x216036c: je     2160487
    0x2160372: mov    DWORD PTR [rsp+0x14],r12d
    0x2160377: mov    QWORD PTR [rsp+0x20],rax
    0x216037c: mov    DWORD PTR [rsp+0xc],r13d
    0x2160381: mov    DWORD PTR [rsp+0x10],ebx
    0x2160385: mov    QWORD PTR [rsp+0x18],r15
    0x216038a: lea    rsi,[rip+0xc9c9c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2160391: mov    rdi,rsp
    0x2160394: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2160399: mov    rbx,rbp
    0x216039c: lea    rbp,[rbp+0x18]
    0x21603a0: mov    rdi,rbp
    0x21603a3: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21603a8: mov    r15,rax
    0x21603ab: mov    rdi,rbp
    0x21603ae: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21603b3: mov    r12,rax
    0x21603b6: cmp    r15,r12
    0x21603b9: je     2160422
    0x21603bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21603c0: mov    ebp,DWORD PTR [r15]
    0x21603c3: mov    rdi,r14
    0x21603c6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21603cb: mov    rdi,rax
    0x21603ce: mov    esi,ebp
    0x21603d0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21603d5: mov    rbp,rax
    0x21603d8: test   rbp,rbp
    0x21603db: je     2160419
    0x21603dd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21603e2: mov    r13,rax
    0x21603e5: mov    rdi,rbp
    0x21603e8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21603ed: mov    rdi,r13
    0x21603f0: mov    esi,eax
    0x21603f2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21603f7: mov    rdi,rax
    0x21603fa: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21603ff: mov    rdi,rsp
    0x2160402: mov    rsi,rax
    0x2160405: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x216040a: mov    rdi,rsp
    0x216040d: lea    rsi,[rip+0xdd7f0d]        # 2f38321 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x781>
    0x2160414: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x2160419: add    r15,0x4
    0x216041d: cmp    r12,r15
    0x2160420: jne    21603c0
    0x2160422: mov    r15d,DWORD PTR [rsp+0x14]
    0x2160427: mov    rbp,QWORD PTR [rsp+0x20]
    0x216042c: mov    rax,QWORD PTR [rbp+0x0]
    0x2160430: mov    r14,QWORD PTR [rax+0x10]
    0x2160434: mov    bl,BYTE PTR [rbx+0x11]
    0x2160437: mov    rdi,rsp
    0x216043a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x216043f: mov    r10,rax
    0x2160442: test   bl,bl
    0x2160444: lea    rax,[rip+0xccc236]        # 2e2c681 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x221>
    0x216044b: lea    rbx,[rip+0xda438c]        # 2f047de <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x29e>
    0x2160452: cmove  rbx,rax
    0x2160456: lea    rsi,[rip+0xccc20c]        # 2e2c669 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x209>
    0x216045d: mov    eax,0x0
    0x2160462: mov    rdi,rbp
    0x2160465: mov    edx,DWORD PTR [rsp+0xc]
    0x2160469: mov    ecx,DWORD PTR [rsp+0x10]
    0x216046d: mov    r8,QWORD PTR [rsp+0x18]
    0x2160472: mov    r9d,r15d
    0x2160475: push   r10
    0x2160477: push   rbx
    0x2160478: call   r14
    0x216047b: add    rsp,0x10
    0x216047f: mov    rdi,rsp
    0x2160482: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2160487: add    rsp,0x28
    0x216048b: pop    rbx
    0x216048c: pop    r12
    0x216048e: pop    r13
    0x2160490: pop    r14
    0x2160492: pop    r15
    0x2160494: pop    rbp
    0x2160495: ret
    0x2160496: jmp    2160498
    0x2160498: mov    rbx,rax
    0x216049b: mov    rdi,rsp
    0x216049e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21604a3: mov    rdi,rbx
    0x21604a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2160330);
}

namespace {
using Simulation::Initialization::StartingGrants;

int battleAdd(int a, int b) {
    return int(unsigned(a) + unsigned(b));
}

Simulation::Stats::Unit battleStats(const StartingGrants& grants, const Unit::Instance& unit) {
    const auto& row = grants.types.at(unit.GetType());
    return {unit.health, unit.GetType(), row.domain, row.ranged, row.bombard, unit.hero_ranged_modifier};
}

int battleStrength(const StartingGrants& grants, const Unit::Instance& unit) {
    return std::max(unit.health.GetCombat(false), battleStats(grants, unit).GetRangedCombat());
}

bool battleCombatant(const StartingGrants& grants, const Unit::Instance& unit) {
    if (unit.health.GetCombat(false) > 0) return true;
    const auto stats = battleStats(grants, unit);
    return stats.GetRangedCombat() > 0 || stats.GetBombardCombat() > 0;
}

const Unit::Instance* battleUnit(StartingGrants& grants, const Player::ComponentID& id) {
    if (!id.IsValid() || unsigned(id.GetPlayer()) >= grants.game.players.size() ||
        !grants.game.processor.players[id.GetPlayer()].valid) return nullptr;
    auto owner = grants.players.find(id.GetPlayer());
    return owner == grants.players.end() ? nullptr : owner->second.FindByID(id.GetID());
}

int districtThreat(Simulation::DistrictConstruction::World& sites, const Player::ComponentID& key,
                   const Unit::Instance& member, int& incoming) {
    auto* district = sites.EditDistrict(key);
    if (!district || !district->GetCombat()) return 0;
    auto* city = district->EditCity(sites);
    if (!city || !sites.city_defenses) throw std::logic_error("missing operation district defenses");
    const auto defenses = sites.city_defenses(*city);
    const auto& map = sites.terrain.builder.yields.map;
    std::optional<int> range;
    if (const auto* def = district->GetDefinition(sites.definitions); def && Context::Globals::GetContext()) {
        const auto* row = Definitions::GetDistrict_XP2Definitions().Find(def->hash);
        if (row) range = row->GetAttackRange();
    }
    const Simulation::CityRangeAttack::District source{{key.GetOwner(), key.GetID()}, district->GetLocation(map),
        *city, *district->GetCombat(), defenses, range, district->IsComplete(), district->IsPillaged()};
    if (source.combat.CanAttack(source.OuterHP(), defenses.max_ranged_strength_trained, city->turn.combat) &&
        map.GetPlotDistance(member.GetLocation(), source.location) <= source.GetAttackRange()) {
        FixedPointT<8> defense;
        defense = member.health.GetCombat(false);
        incoming = battleAdd(incoming, Simulation::CityRangeAttack::Manager::CalculateDamage(
            source.Strength(), defense.raw, nullptr));
    }
    return FixedPointT<8>::AsInt(source.Strength());
}

PlotCoord nonWarTarget(const Player::Instance& player, const Targets& targets,
                       const PlotCoord& rally, const PlotCoord& target) {
    using Simulation::Hexspace;
    const auto& map = *player.game->map;
    const auto& world = player.roster->player.world;
    const HEXVec start(float(Hexspace::PlotXToX(rally)), float(rally.y));
    HEXVec pos(float(Hexspace::PlotXToX(target)), float(target.y));
    const HEXVec delta(pos.x - start.x, pos.y - start.y);
    const int distance = int(std::max({std::abs(delta.x), std::abs(delta.y), std::abs(delta.z)}));
    if (!distance) return rally;
    const HEXVec step(delta.x / distance, delta.y / distance);
    // XP2 tests the unrounded vector for arrival and rounds only for the plot lookup.
    while (pos.x != start.x || pos.y != start.y || pos.z != start.z) {
        const auto hex = Hex::RoundToInt(pos);
        const auto* plot = map.GetPlot(Hexspace::XToPlotX(hex.i, hex.j), hex.j);
        if (!plot) break;
        const int owner = world.cities.YieldRules()->plots.at(plot->index).GetOwner();
        if (owner == player.GetID() || owner == -1) return plot->GetLocation();
        const auto* diplomacy = player.GetDiplomacy();
        if (!diplomacy) diplomacy = world.diplomacy.at(player.GetID()).relations;
        const auto* foreign = player.game->players.at(owner).GetDiplomacy();
        if ((diplomacy && diplomacy->open_borders_from.at(owner)) ||
            targets.relations->IsAllied(player.GetID(), owner) ||
            targets.relations->IsPermanentlyAllied(player.GetID(), owner) ||
            !(foreign ? foreign->enforce_borders : world.diplomacy.at(owner).CanEnforceBorders()))
            return plot->GetLocation();
        pos.x -= step.x;
        pos.y -= step.y;
        pos.z = -pos.x - pos.y;
    }
    return rally;
}
} // namespace

// Linux XP2 RVA 0x21604b0
int OperationTeam::FindBattleLinesAgainst(PlayerTypes enemyPlayer, const char* /*operationName*/) {
    if (!m_player) return 0;
    m_hasEnemiesNear = false;
    m_teamTargets.clear();
    m_endangeredMembers.clear();
    m_localEnemyStrength = m_localTeamStrength = 0;
    if (m_teamMembers.empty()) return 0;
    if (!m_player->external_targets) throw std::logic_error("missing operation targets");
    const auto& map = *m_player->game->map;
    const auto& targets = m_player->GetTargets();
    std::vector<PlotCoord> positions;
    positions.reserve(m_teamMembers.size());
    int x = 0, y = 0, count = 0;
    AiTargetType civilian{-1}, high{-1}, combatDistrict{-1}, passiveDistrict{-1};
    if (targets.GetTargetList().size()) {
        if (!targets.targetTypes && !Context::Globals::GetContext())
            throw std::logic_error("missing operation target definitions");
        civilian = targets.resolve("TARGET_CIVILIAN");
        high = targets.resolve("TARGET_HIGH_PRIORITY_UNIT");
        combatDistrict = targets.resolve("TARGET_ENEMY_COMBAT_DISTRICT");
        passiveDistrict = targets.resolve("TARGET_ENEMY_PASSIVE_DISTRICT");
    }
    for (unsigned id : m_teamMembers) {
        const auto* unit = m_player->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto& location = unit->GetLocation();
        x = battleAdd(x, Simulation::Hexspace::PlotXToX(location));
        y = battleAdd(y, location.y);
        ++count;
        bool counted = false;
        int incoming = 0;
        for (const auto& target : targets) {
            auto& grants = *m_player->game->grants;
            const auto& movement = m_player->GetUnits()->movement;
            const auto type = target.TargetType;
            if (((type >= civilian && type <= high) || type == combatDistrict || type == passiveDistrict) &&
                map.GetPlotDistance(location, target.Location) <=
                    int(2u * unsigned(movement.units.at(unit->GetID()).GetBaseMoves()))) {
                if (!counted) {
                    const auto* planner = unit->GetAiPlanner();
                    if (planner && planner->CanReach(target.Location, 1, unit->range > 0, unit->range, nullptr)) {
                        m_localTeamStrength = battleAdd(m_localTeamStrength, battleStrength(grants, *unit));
                        counted = true;
                    }
                }
                bool supported = false;
                const auto owner = unit->GetOwner();
                const auto layer = unit->GetLocationLayer(grants.occupants);
                // Linux XP2 RVA 0x21644b0
                map.IterateRing(unit->GetPlot(map), 1, [&](const Map::IInstance::Plot* plot) {
                    if (supported) return;
                    for (auto key : grants.occupants.GetUnits(plot->GetLocation(), layer))
                        supported |= key.owner == owner;
                });
                const auto& key = target.TargetId;
                const Unit::Instance* enemy = nullptr;
                int districtStrength = 0;
                if (key.GetType() == 1) {
                    enemy = battleUnit(grants, key);
                    if (enemy) {
                        const int distance = map.GetPlotDistance(enemy->GetLocation(), location);
                        const bool exposed = battleCombatant(grants, *enemy) && !supported;
                        if (exposed && !m_player->influence_map)
                            throw std::logic_error("missing operation influence map");
                        if (exposed && (m_player->GetInfluenceMap().GetInfluence(location) > 0 || type == high) &&
                            (distance <= grants.players.at(enemy->GetOwner()).movement.units.at(enemy->GetID()).GetMaxMoves() ||
                             distance <= enemy->range)) {
                            FixedPointT<8> defender, attacker;
                            defender = unit->health.GetCombat(false);
                            attacker = battleStrength(grants, *enemy);
                            incoming = battleAdd(incoming, Simulation::Combat::CalculateUnitVsUnitDamage(
                                {defender.raw}, {attacker.raw}, nullptr));
                        }
                    }
                } else if (key.GetType() == 3) {
                    auto* sites = targets.sites_;
                    if (const auto* roster = m_player->game->players.at(key.GetOwner()).GetDistricts();
                        roster && roster->sites) sites = roster->sites;
                    if (sites) districtStrength = districtThreat(*sites, key, *unit, incoming);
                }

                // Damage is per observation, but strength and positions are per component.
                // Linux XP2 RVA 0x2164550
                const auto same = [&](const AiTarget& other) { return other.TargetId == key; };
                if (std::ranges::none_of(m_teamTargets, same)) {
                    m_teamTargets.push_back(target);
                    positions.push_back(target.Location);
                    m_localEnemyStrength = battleAdd(m_localEnemyStrength,
                        enemy ? battleStrength(grants, *enemy) : districtStrength);
                }
            }

            if (std::ranges::find(m_endangeredMembers, unit->GetID()) != m_endangeredMembers.end()) continue;
            if (incoming > 0 && !battleCombatant(grants, *unit)) {
                if (Simulation::FormationCommands::GetUnitCount(*movement.GetFormation(unit->GetID())) == 1 &&
                    Simulation::Initialization::GetUnitCount(grants, *unit->GetPlot(map)) == 1)
                    m_endangeredMembers.push_back(unit->GetID());
            } else if (battleAdd(unit->health.damage, incoming) > unit->health.max_damage) {
                m_endangeredMembers.push_back(unit->GetID());
            }
        }
    }
    if (!count) return 0;
    x /= count;
    y /= count;
    m_opPositions[3] = {Simulation::Hexspace::XToPlotX(x, y), y};
    const int enemy = int(enemyPlayer);
    if (enemy != -1 && !targets.relations) throw std::logic_error("missing operation diplomacy");
    const auto& players = m_player->game->processor.players;
    const bool atWar = unsigned(enemy) < players.size() && players[enemy].valid && players[enemy].IsAlive() &&
        targets.relations->IsAtWar(m_player->GetID(), enemy);
    m_opPositions[5] = enemy == -1 || atWar ? m_opPositions[1] :
        nonWarTarget(*m_player, targets, m_opPositions[0], m_opPositions[1]);
    if (positions.empty()) return 0;
    m_hasEnemiesNear = true;
    // Unlike the signed member centroid, XP2 divides both target sums as unsigned words.
    unsigned tx = 0, ty = 0;
    for (auto pos : positions) {
        tx += unsigned(Simulation::Hexspace::PlotXToX(pos));
        ty += unsigned(pos.y);
    }
    const auto n = unsigned(positions.size());
    const int midX = int(tx / n + unsigned(x)) / 2;
    const int midY = int(ty / n + unsigned(y)) / 2;
    m_opPositions[4] = {Simulation::Hexspace::XToPlotX(midX, midY), midY};
    return m_localEnemyStrength;
}

// Linux XP2 RVA 0x2161310
int OperationTeam::AddUnitList() {
    // Slot zero is the fallback for out-of-range requests.
    if (m_memberStorage.empty()) {
        m_memberStorage.emplace_back();
        m_memberStorageLocation.push_back(PlotCoord::Default());
    }
    m_memberStorage.emplace_back();
    m_memberStorageLocation.push_back(PlotCoord::Default());
    return int(m_memberStorage.size() - 1);
}

// Linux XP2 RVA 0x2161360
GameCore::IdList & OperationTeam::GetUnitList(unsigned int list) {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x2161390
const GameCore::IdList & OperationTeam::GetUnitList(unsigned int list) const {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x21613c0
GameCore::PlotCoord & OperationTeam::GetUnitListLocation(unsigned int list) {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x21613f0
const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(unsigned int list) const {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x2161420
void OperationTeam::UpdateMovePoints() {
    if (!m_player) return;
    const auto& map = *m_player->game->map;
    const auto width = map.GetGridWidth(), height = map.GetGridHeight();
    const bool wrapX = map.IsWrapX(), wrapY = map.IsWrapY();
    auto delta = [&](Simulation::PlotCoord a, Simulation::PlotCoord b) {
        return GameCore::Map::IInstance::GetPlotDelta(a, b, width, height, wrapX, wrapY);
    };
    auto& rally = m_opPositions[0];
    const auto& target = m_opPositions[1];
    if (!rally.IsValid()) rally = target;
    const auto axis = delta(target, rally);
    const double magnitude = Simulation::Regions::HexMagnitudeSq(axis);
    const Simulation::PlotCoord origin{Simulation::Hexspace::PlotXToX(rally), rally.y};
    auto candidate = origin;
    double best = 0;
    bool naval = false;
    for (unsigned id : m_teamMembers) {
        const auto* unit = m_player->EditUnits()->FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        naval |= m_player->game->grants->types.at(unit->GetType()).domain == 0;
        const double along = Simulation::Regions::HexDotProduct(delta(rally, unit->GetLocation()), axis);
        if (along > 0) continue;
        const double remaining = Simulation::Regions::HexDotProduct(delta(target, unit->GetLocation()), axis);
        if (best > along && remaining * along <= 0) {
            candidate.x = origin.x - int(axis.x * along / magnitude);
            candidate.y = origin.y - int(axis.y * along / magnitude);
            best = along;
        }
    }
    candidate.x = Simulation::Hexspace::XToPlotX(candidate);
    const auto* plot = map.GetPlot(candidate);
    if (plot && candidate.IsValid()) {
        const auto& rules = *m_player->roster->player.world.cities.YieldRules();
        const auto& tile = rules.plots.at(plot->index);
        if (!tile.impassable && (tile.GetOwner() == m_player->GetID() ||
            (tile.GetOwner() == -1 && !m_teamDef->SafeRallyPoint))) rally = candidate;
        if (naval && !tile.IsWater(rules.defs)) {
            candidate.SetInvalid();
            map.IterateNeighbors(map.GetPlot(target), 3, [&](const GameCore::Map::IInstance::Plot* neighbor) {
                if (!candidate.IsValid() && rules.plots.at(neighbor->index).IsWater(rules.defs))
                    candidate = neighbor->GetLocation();
            });
            if (candidate.IsValid()) rally = candidate;
        }
    }
    if (rally.IsValid())
        if (const auto* resolved = map.GetPlot(rally)) rally = resolved->GetLocation();
}

// Linux XP2 RVA 0x21674e0
void OperationTeam::SetRallyPoint(const Simulation::PlotCoord & rally) {
    m_opPositions[0] = rally;
}

// Linux XP2 RVA 0x21674f0
void OperationTeam::SetTargetPoint(const Simulation::PlotCoord& target) {
    m_opPositions[1] = target;
}

// Linux XP2 RVA 0x2167510
bool OperationTeam::MeetsMinimumRequirements() const { return m_isAtMinimums; }

// Linux XP2 RVA 0x26d7660
OperationTeam::iterator OperationTeam::begin() {
    return m_teamMembers.data();
}

// Linux XP2 RVA 0x26d7670
OperationTeam::iterator OperationTeam::end() {
    return m_teamMembers.data() + m_teamMembers.size();
}

// Linux XP2 RVA 0x26d8160
void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    m_endangeredMembers.push_back(unitId);
}

// Linux XP2 RVA 0x26f4a60
bool OperationTeam::HasEnemiesInArea() const { return m_hasEnemiesNear; }

// Linux XP2 RVA 0x26f4a70
const GameCore::IdList & OperationTeam::GetNewUnits() const {
    return m_newTeamMembers;
}

// Linux XP2 RVA 0x26f4a80
unsigned int OperationTeam::size() const {
    return static_cast<unsigned>(m_teamMembers.size());
}

// Linux XP2 RVA 0x26f4aa0
const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    return m_endangeredMembers;
}

// Linux XP2 RVA 0x26f4ab0
int OperationTeam::GetStrengthAdvantage() const {
    return int(unsigned(m_localTeamStrength) - unsigned(m_localEnemyStrength));
}

// Linux XP2 RVA 0x2702c40
bool OperationTeam::HasUnitList(unsigned int list) const {
    return list < m_memberStorage.size();
}

// Linux XP2 RVA 0x2702cb0
bool OperationTeam::HasUnitListLocation(unsigned int list) const {
    return list < m_memberStorageLocation.size();
}

} // namespace GameCore::AI::Operation
