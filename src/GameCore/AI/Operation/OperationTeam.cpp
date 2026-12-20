#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/Game/Initialization.hpp"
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
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"

#include "GameCore/Game/StartingGrants.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "Hex/Functions.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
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
        const auto* unit = units->units.Slots().Find(id);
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
                                    type.bombard, unit->health.ranged_modifier, unit->health.GetBombardStrengthModifier()};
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

namespace {
using Simulation::Initialization::StartingGrants;

int battleAdd(int a, int b) {
    return int(unsigned(a) + unsigned(b));
}

Simulation::Stats::Unit battleStats(const StartingGrants& grants, const Unit::Instance& unit) {
    const auto& row = grants.types.at(unit.GetType());
    return {unit.health, unit.GetType(), row.domain, row.ranged, row.bombard, unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
}

int battleStrength(const StartingGrants& grants, const Unit::Instance& unit) {
    return std::max(unit.health.GetCombat(false), battleStats(grants, unit).GetRangedCombat());
}

using RecruitList = std::vector<Unit::Instance*>;

const Map::IInstance& recruitmentMap(const Player::Instance* player) {
    if (const auto* map = Context::Globals::GetMap()) return map->grid;
    if (!player || !player->game->map) throw std::logic_error("operation recruitment requires the active map");
    return *player->game->map;
}

void removeRecruits(RecruitList& pool, const RecruitList& desired) {
    for (auto* unit : desired) {
        auto it = std::find(pool.begin(), pool.end(), unit);
        if (it != pool.end()) pool.erase(it);
    }
}

// The minimum pass exempts its own requirement and projects the entire shortage.
// The strength pass projects one extra member against every requirement.
bool fitsRequirements(const OperationTeam& team, const Definition::UnitAiInfoReferenceCollection& roles,
                      const TeamRequirement* minimum, unsigned additions, unsigned projectedSize) {
    auto matches = [&](const TeamRequirement& req) {
        return std::count_if(roles.begin(), roles.end(), [&](const auto* info) {
            return info->GetAiTypeHash() == unsigned(req.UnitTagHash);
        }) != 0;
    };
    if (minimum && !matches(*minimum)) return false;
    bool matched = minimum != nullptr;
    const auto& requirements = team.m_teamDef->Requirements;
    for (std::size_t i = 0; i < requirements.size(); ++i) {
        const auto& req = requirements[i];
        if (&req == minimum) continue;
        if (!matches(req)) {
            if (req.MinPercentage == 1.f) return false;
            continue;
        }
        matched = true;
        const int have = team.m_perRequirement[i];
        if (req.MaxUnits >= 0 && have >= req.MaxUnits) return false;
        if (req.MaxPercentage >= 0) {
            const unsigned next = unsigned(have) + additions;
            const float projected = minimum ? float(next) : float(int(next));
            if (projected > req.MaxPercentage * float(projectedSize)) return false;
        }
    }
    return matched;
}

RecruitList::iterator nearestRecruit(RecruitList& choices, const Map::IInstance& map,
                                     const PlotCoord& origin, const StartingGrants* heroes) {
    auto best = choices.begin();
    int distance = -1;
    bool foundHero = false;
    for (auto it = choices.begin(); it != choices.end(); ++it) {
        const auto& unit = **it;
        bool hero = false;
        if (heroes) {
            hero = heroes->hero_manager ? heroes->hero_manager->GetUnitHeroClassType(unit.GetType()) != -1 :
                std::ranges::find(heroes->hero_types, heroes->types.at(unit.GetType()).hash) != heroes->hero_types.end();
        }
        const int current = map.GetPlotDistance(unit.GetLocation(), origin);
        // Every hero replaces the incumbent. Ordinary ties keep the first candidate.
        if (hero || (!foundHero && (distance < 0 || current < distance))) {
            distance = current;
            foundHero = hero;
            best = it;
        }
    }
    return best;
}
} // namespace

// Linux XP2 RVA 0x215ef50
bool OperationTeam::ChooseForRecruiting(RecruitList& possibleUnits, FixedPoint enemyStrength,
                                        const Player::Instance* enemy, bool ongoingRecruitment,
                                        int range, const String::Basic& opName) {
    if (!m_teamDef) return false;
    RecruitList desired;
    desired.reserve(possibleUnits.size());
    if (range > 0) {
        const auto center = PlotCoord::Copy(m_opPositions[ongoingRecruitment ? 1 : 0]);
        const auto& grid = recruitmentMap(m_player);
        std::erase_if(possibleUnits, [&](const auto* unit) {
            return grid.GetPlotDistance(unit->GetLocation(), center) > range;
        });
    }
    if (m_player) {
        std::erase_if(possibleUnits, [&](const auto* unit) {
            const auto& manager = Simulation::Initialization::UnitManager::ForPlayer(*m_player->game->grants,
                                                                                     m_player->GetID());
            return manager.training.IsUnitObsolete(unit->GetType());
        });
        if (m_player && (RecruitToMinimums(possibleUnits, desired, opName) || ongoingRecruitment)) {
            const auto multiplier = ongoingRecruitment ? m_teamDef->OngoingStrengthAdvantage : m_teamDef->StrengthAdvantage;
            const auto advantage = m_player->GetMilitaryAI().GetOperationAdvantage(FixedPoint{multiplier}, enemy, {});
            RecruitToStrength(possibleUnits, desired, enemyStrength.AsInt(), advantage, opName);
        }
    }
    possibleUnits = desired;
    for (auto* unit : desired) AssignToTeam(unit);
    if (!desired.empty()) UpdateUnits(UINT32_MAX, enemyStrength, enemy, true, false);
    return !desired.empty();
}

// Linux XP2 RVA 0x215f340
bool OperationTeam::RecruitToMinimums(RecruitList& recruitFrom, RecruitList& desiredUnits, const String::Basic&) {
    if (recruitFrom.empty()) return m_isAtMinimums;
    const auto& map = recruitmentMap(m_player);
    const unsigned members = size();
    desiredUnits.reserve(desiredUnits.size() + recruitFrom.size());
    const auto& requirements = m_teamDef->Requirements;
    if (m_perRequirement.size() != requirements.size()) m_perRequirement.assign(requirements.size(), 0);
    bool enough = true;
    for (std::size_t i = 0; i < requirements.size(); ++i) {
        const auto& req = requirements[i];
        const int have = m_perRequirement[i];
        int minimum = req.MinUnits;
        if (minimum <= have) {
            // The gate counts earlier picks, but XP2 truncates the original membership product.
            if (!(req.MinPercentage * float(members + unsigned(desiredUnits.size())) > float(have))) continue;
            minimum = int(req.MinPercentage * float(int(members)));
        }
        const unsigned needed = unsigned(minimum) - unsigned(have);
        RecruitList choices;
        choices.reserve(recruitFrom.size());
        for (auto* unit : recruitFrom) {
            const auto& roles = Definitions::GetUnitDefinitions().At(unit->GetType())->GetAiInfoCollection();
            if (fitsRequirements(*this, roles, &req, needed, members + needed)) choices.push_back(unit);
        }
        if (choices.size() <= needed) {
            if (choices.size() < needed) enough = false;
            desiredUnits.insert(desiredUnits.end(), choices.begin(), choices.end());
        } else {
            for (unsigned j = 0; j < needed; ++j) {
                auto best = nearestRecruit(choices, map, m_opPositions[0], nullptr);
                desiredUnits.push_back(*best);
                choices.erase(best);
            }
        }
    }
    // One candidate may satisfy multiple rows before the single removal pass.
    removeRecruits(recruitFrom, desiredUnits);
    return enough;
}

// Linux XP2 RVA 0x215fa40
bool OperationTeam::RecruitToStrength(RecruitList& recruitFrom, RecruitList& desiredUnits, int enemyStrength,
                                      FixedPoint advantageNeeded, const String::Basic&) {
    const auto target = FixedPoint::FromRaw(battleAdd(advantageNeeded.raw, FixedPoint{enemyStrength}.raw));
    if (target.raw <= 0 || recruitFrom.empty()) return true;
    const auto& map = recruitmentMap(m_player);
    const auto& grants = *m_player->game->grants;
    const unsigned projectedSize = size() + unsigned(desiredUnits.size()) + 1;
    int strength = 0;
    for (auto id : m_teamMembers) {
        const auto* unit = m_player->GetUnits()->units.Slots().Find(id);
        if (unit) strength = battleAdd(strength, battleStrength(grants, *unit));
    }
    for (auto* unit : desiredUnits) strength = battleAdd(strength, battleStrength(grants, *unit));

    RecruitList choices;
    choices.reserve(recruitFrom.size());
    for (auto* unit : recruitFrom) {
        const auto& roles = Definitions::GetUnitDefinitions().At(unit->GetType())->GetAiInfoCollection();
        if (!unit->operations.IsDelayedDeath() && fitsRequirements(*this, roles, nullptr, 1, projectedSize))
            choices.push_back(unit);
    }
    while (strength < target.AsInt() && !choices.empty()) {
        auto best = nearestRecruit(choices, map, m_opPositions[0], &grants);
        const int contribution = battleStrength(grants, **best);
        desiredUnits.push_back(*best);
        strength = battleAdd(strength, contribution);
        choices.erase(best);
    }
    removeRecruits(recruitFrom, desiredUnits);
    return strength >= target.AsInt();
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
bool battleCombatant(const StartingGrants& grants, const Unit::Instance& unit) {
    if (unit.health.GetCombat(false) > 0) return true;
    const auto stats = battleStats(grants, unit);
    return stats.GetRangedCombat() > 0 || stats.GetBombardCombat() > 0;
}

const Unit::Instance* battleUnit(StartingGrants& grants, const Player::ComponentID& id) {
    if (!id.IsValid() || unsigned(id.GetPlayer()) >= grants.game.players.size() ||
        !grants.game.processor.players[int(id.GetPlayer())].valid) return nullptr;
    auto owner = grants.players.find(int(id.GetPlayer()));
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
    const Simulation::CityRangeAttack::District source{{int(key.GetOwner()), key.GetID()}, district->GetLocation(map),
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
        civilian = targets.resolve("TARGET_CIVILIAN_UNIT");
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
                        supported |= int(key.GetOwner()) == owner;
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
                    if (const auto* roster = m_player->game->players.at(int(key.GetOwner())).GetDistricts();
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
