#include "FixedPointT.inl"
#include "GameCore/Player/BoostSupportAccess.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Hex/Functions.hpp"
#include "GameCore/AI/Operation/OperationTeam.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "HEXVec.hpp"
#include "HEXVec_i.hpp"

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
}

// Linux XP2 RVA 0x2167510
bool GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const {
    return m_isAtMinimums;
}

// Linux XP2 RVA 0x26f4a60
bool GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const {
    return m_hasEnemiesNear;
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215c8b0
void OperationTeam::Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def) {
    m_player = player;
    m_teamDef = &def;
}

// Linux XP2 RVA 0x215d610
GameCore::UnitTypes OperationTeam::GetNeededUnit() const {
    return m_neededUnit;
}

// Linux XP2 RVA 0x215e410
bool OperationTeam::IsFullStrengfth(const GameCore::Player::Instance *, bool) const {
    return m_isFullStrength;
}

// Linux XP2 RVA 0x2161360
GameCore::IdList & OperationTeam::GetUnitList(uint list) {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x2161390
const GameCore::IdList & OperationTeam::GetUnitList(uint list) const {
    return m_memberStorage[list < m_memberStorage.size() ? list : 0];
}

// Linux XP2 RVA 0x26d8160
void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    m_endangeredMembers.push_back(unitId);
}

// Linux XP2 RVA 0x26f4a70
const GameCore::IdList & OperationTeam::GetNewUnits() const {
    return m_newTeamMembers;
}

// Linux XP2 RVA 0x26f4a80
uint OperationTeam::size() const {
    return static_cast<unsigned>(m_teamMembers.size());
}

// Linux XP2 RVA 0x26f4aa0
const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    return m_endangeredMembers;
}

// Linux XP2 RVA 0x2702c40
bool OperationTeam::HasUnitList(uint list) const {
    return list < m_memberStorage.size();
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

namespace {
using RecruitVector = ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
using RecruitChoices = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace

// Linux XP2 RVA 0x215d910
bool OperationTeam::MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag,
                                           GameCore::UnitAITypes supportTag, GameCore::UnitAITypes) {
    m_formationPairs.clear();
    bool ready = true;
    RecruitChoices possibleUnits[4];
    if (combatTag != GameCore::UnitAITypes{-1}) {
        for (auto & id : m_teamMembers) {
            auto * unit = m_player->GetUnits().Find(id);
            if (!unit || unit->IsDelayedDeath() || unit->GetFormationClass() != GameCore::FormationClassTypes{0} ||
                !GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), combatTag) ||
                (civilianTag == GameCore::UnitAITypes{-1} && supportTag == GameCore::UnitAITypes{-1}))
                continue;
            if (!unit->GetFormation()->IncludesUnitOfClass(GameCore::FormationClassTypes{2}) &&
                !unit->GetFormation()->IncludesUnitOfClass(GameCore::FormationClassTypes{1}))
                possibleUnits[0].push_back(unit);
        }
    }
    if (civilianTag != GameCore::UnitAITypes{-1} || supportTag != GameCore::UnitAITypes{-1}) {
        for (auto & id : m_teamMembers) {
            auto * unit = m_player->GetUnits().Find(id);
            if (unit && !unit->IsDelayedDeath()) {
                const bool eligible = GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), civilianTag) ||
                                      GameCore::AI::UnitProduction::HasUnitAiType(unit->GetType(), supportTag);
                const bool noncombat = unit->GetFormationClass() == GameCore::FormationClassTypes{2} ||
                                       unit->GetFormationClass() == GameCore::FormationClassTypes{1};
                if (!unit->IsDelayedDeath() && noncombat && eligible && combatTag != GameCore::UnitAITypes{-1}) {
                    if (unit->GetFormation()->IncludesUnitOfClass(GameCore::FormationClassTypes{0})) continue;

                    unsigned int bestTurns = 4;
                    GameCore::FixedPoint bestMoves(0);
                    const GameCore::Unit::Instance * best = nullptr;
                    for (auto & escort : possibleUnits[0]) {
                        unsigned int turns;
                        GameCore::FixedPoint moves;
                        if (escort->GetAiPlanner() && escort->GetAiPlanner()->TurnsTo(unit->GetLocation(), turns, moves)) {
                            if (turns < bestTurns || (turns == bestTurns && moves < bestMoves)) {
                                bestTurns = turns;
                                bestMoves = moves;
                                best = escort;
                            }
                        }
                    }
                    if (!best) {
                        possibleUnits[1].push_back(unit);
                        continue;
                    }
                    FormationPairs meetup;
                    meetup.FirstUnit = unit->GetID();
                    meetup.SecondUnit = best->GetID();
                    meetup.Location = unit->GetLocation();
                    m_formationPairs.push_back(meetup);
                    if (bestTurns > 1) ready = false;
                }
            }
        }
    }
    return ready;
}

// Linux XP2 RVA 0x2161420
void OperationTeam::UpdateMovePoints() {
    if (!m_player) return;
    const auto * map = GameCore::Context::Globals::GetMap();
    const int width = map->GetGridWidth();
    const int height = map->GetGridHeight();
    const bool wrapX = map->IsWrapX();
    const bool wrapY = map->IsWrapY();
    auto & rally = m_opPositions[0];
    const auto & target = m_opPositions[1];
    if (!rally.IsValid()) rally = target;
    const auto axis = GameCore::Map::GetPlotDelta(target, rally, width, height, wrapX, wrapY);
    const double magnitude = GameCore::Map::HexMagnitudeSq(axis);
    GameCore::PlotCoord origin(rally);
    origin.x = GameCore::Map::Hexspace::PlotXToX(rally.x, rally.y);
    GameCore::PlotCoord candidate(origin);
    double best = 0.0;
    bool naval = false;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (!unit || unit->IsDelayedDeath()) continue;
        naval |= unit->GetDomain() == GameCore::DomainTypes{0};
        const auto fromRally = GameCore::Map::GetPlotDelta(rally, unit->GetLocation(), width, height, wrapX, wrapY);
        const double along = GameCore::Map::HexDotProduct(fromRally, axis);
        if (along > 0.0) continue;
        const auto fromTarget = GameCore::Map::GetPlotDelta(target, unit->GetLocation(), width, height, wrapX, wrapY);
        const double remaining = GameCore::Map::HexDotProduct(fromTarget, axis);
        if (remaining * along > 0.0) continue;
        if (best > along) {
            candidate.x = origin.x - int(axis.x * along / magnitude);
            candidate.y = origin.y - int(axis.y * along / magnitude);
            best = along;
        }
    }
    candidate = GameCore::PlotCoord(GameCore::Map::Hexspace::XToPlotX(candidate.x, candidate.y), candidate.y);
    const auto * plot = map->GetPlot(candidate);
    if (candidate.IsValid() && plot && !plot->IsImpassable() &&
        (plot->GetOwner() == GameCore::PlayerTypes{-1} || plot->GetOwner() == m_player->GetID()) &&
        (!m_teamDef->SafeRallyPoint || plot->GetOwner() == m_player->GetID()))
        rally = candidate;
    if (naval && plot && !plot->IsWater()) {
        candidate.SetInvalid();
        auto nearestWaterPoint = [&candidate](const GameCore::Map::Plot::Instance * neighbor) {
            if (!candidate.IsValid() && neighbor->IsWater()) candidate = neighbor->GetLocation();
        };
        const auto * targetPlot = map->GetPlot(target);
        map->IterateNeighbors(targetPlot, 3, nearestWaterPoint);
        if (candidate.IsValid()) rally = candidate;
    }
    if (rally.IsValid() && map->GetPlot(rally)) rally = map->GetPlot(rally)->GetLocation();
}

// Linux XP2 RVA 0x215ef50
bool OperationTeam::ChooseForRecruiting(RecruitVector & possibleUnits, GameCore::FixedPoint enemyStrength,
                                        const GameCore::Player::Instance * enemy, bool ongoingRecruitment,
                                        int range, const ::String::Basic & opName) {
    if (!m_teamDef) return false;
    (void)m_teamMembers.size();
    RecruitVector desired;
    desired.reserve(possibleUnits.size());
    if (range > 0) {
        const GameCore::PlotCoord from(ongoingRecruitment ? m_opPositions[1] : m_opPositions[0]);
        const auto & map = GameCore::Context::Globals::GetMap();
        possibleUnits.erase(std::remove_if(possibleUnits.begin(), possibleUnits.end(),
            [from, &map, range](GameCore::Unit::Instance * unit) {
                return map->GetPlotDistance(unit->GetLocation(), from) > range;
            }), possibleUnits.end());
    }
    if (m_player) {
        const GameCore::Player::Instance & player = *m_player;
        possibleUnits.erase(std::remove_if(possibleUnits.begin(), possibleUnits.end(), [&player](const GameCore::Unit::Instance * unit) {
            return GameCore::Rules::Units::Get().IsUnitObsolete(unit->GetType(), player);
        }), possibleUnits.end());
    }
    if (m_player && (RecruitToMinimums(possibleUnits, desired, opName) || ongoingRecruitment)) {
        GameCore::FixedPoint advantage = m_player->GetMilitaryAI().GetOperationAdvantage(
            GameCore::FixedPoint(ongoingRecruitment ? m_teamDef->OngoingStrengthAdvantage : m_teamDef->StrengthAdvantage),
            enemy, GameCore::FixedPoint(0));
        RecruitToStrength(possibleUnits, desired, enemyStrength.AsInt(), advantage, opName);
    }
    possibleUnits = desired;
    for (auto * unit : desired) AssignToTeam(unit);
    if (desired.size()) UpdateUnits(GameCore::IDType{0xffffffffu}, enemyStrength, enemy, true, false);
    return desired.size() != 0;
}

// Linux XP2 RVA 0x215f340
bool OperationTeam::RecruitToMinimums(RecruitVector & recruitFrom, RecruitVector & desiredUnits,
                                     const ::String::Basic & opName) {
    if (recruitFrom.size() == 0) return m_isAtMinimums;
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(Operation::AI_OPERATION_LOGGING);
    const auto * map = GameCore::Context::Globals::GetMap();
    const int members = static_cast<int>(m_teamMembers.size());
    desiredUnits.reserve(desiredUnits.size() + recruitFrom.size());
    bool enough = true;
    if (m_perRequirement.size() != m_teamDef->Requirements.size())
        m_perRequirement.assign(m_teamDef->Requirements.size(), 0);
    for (unsigned int i = 0; i < m_teamDef->Requirements.size(); ++i) {
        const auto & requirement = m_teamDef->Requirements[i];
        const int have = m_perRequirement[i];
        int minimum = requirement.MinUnits;
        if (minimum <= have) {
            if (!(float(have) < float(members + desiredUnits.size()) * requirement.MinPercentage))
                continue;
            minimum = int(requirement.MinPercentage * float(members));
        }
        const unsigned int needed = static_cast<unsigned int>(minimum) - static_cast<unsigned int>(have);
        RecruitVector choices;
        choices.reserve(recruitFrom.size());
        for (const auto & unit : recruitFrom) {
            const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()));
            const auto & roles = definition->GetAiInfoCollection();
            const auto matchingTypes = std::count_if(
                roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                    return role->GetAiTypeHash() == requirement.UnitTagHash;
                });
            bool possibleUnit = matchingTypes != 0;
            if (!possibleUnit) continue;
            for (unsigned int j = 0; j < m_teamDef->Requirements.size(); ++j) {
                const auto & secondRequirement = m_teamDef->Requirements[j];
                const auto matchingRequirement = std::count_if(
                    roles.begin(), roles.end(), [&secondRequirement](
                        const GameCore::Definition::UnitAiInfo * const & role) {
                        return role->GetAiTypeHash() == secondRequirement.UnitTagHash;
                    });
                if (matchingRequirement != 0) {
                    if (secondRequirement.MaxUnits >= 0 && m_perRequirement[j] >= secondRequirement.MaxUnits) {
                        possibleUnit = false;
                        break;
                    }
                    if (secondRequirement.MaxPercentage >= 0.0f) {
                        const unsigned int next = static_cast<unsigned int>(m_perRequirement[j]) + needed;
                        const float projected = static_cast<float>(next);
                        if (projected > secondRequirement.MaxPercentage * static_cast<float>(members + needed)) {
                            possibleUnit = false;
                            break;
                        }
                    }
                } else if (secondRequirement.MinPercentage > 0.0f && secondRequirement.MinPercentage == 1.0f) {
                    possibleUnit = false;
                    break;
                }
            }
            if (possibleUnit) choices.push_back(unit);
        }
        if (choices.size() <= needed) {
            if (choices.size() < needed) enough = false;
            desiredUnits.push_back(choices.begin(), static_cast<unsigned int>(choices.size()));
        } else {
            for (unsigned int j = 0; j < needed; ++j) {
                int bestDistance = -1;
                auto best = choices.begin();
                for (auto it = choices.begin(); it != choices.end(); ++it) {
                    const int distance = map->GetPlotDistance((*it)->GetLocation(), m_opPositions[0]);
                    if (bestDistance < 0 || distance < bestDistance) {
                        bestDistance = distance;
                        best = it;
                    }
                }
                desiredUnits.push_back(*best);
                choices.erase(best);
            }
        }
    }
    if (desiredUnits.size() == 0 && log) {
        log->Message("%d, %d, %s, No recruits to reach minimum, , , ",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     opName.c_str());
    }
    for (const auto & unit : desiredUnits) {
        for (auto it = recruitFrom.begin(); it != recruitFrom.end(); ++it) {
            if (*it == unit) {
                recruitFrom.erase(it);
                break;
            }
        }
        if (log) {
            log->Message("%d, %d, %s, Recruiting minimums, , , %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                         opName.c_str(),
                         GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()))->GetUnitType());
        }
    }
    return enough;
}

// Linux XP2 RVA 0x215fa40
bool OperationTeam::RecruitToStrength(RecruitVector & recruitFrom, RecruitVector & desiredUnits, int enemyStrength,
                                      GameCore::FixedPoint advantageNeeded, const ::String::Basic & opName) {
    if (GameCore::FixedPoint(enemyStrength) + advantageNeeded <= GameCore::FixedPoint(0.0f) ||
        recruitFrom.size() == 0)
        return true;
    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(Operation::AI_OPERATION_LOGGING);
    const auto * map = GameCore::Context::Globals::GetMap();
    const unsigned int members = static_cast<unsigned int>(m_teamMembers.size() + desiredUnits.size());
    int strength = 0;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (unit) {
            const int combat = unit->GetCombat(false);
            const int ranged = unit->GetRangedCombat();
            strength += combat > ranged ? combat : ranged;
        }
    }
    for (const auto & unit : desiredUnits) {
        const int combat = unit->GetCombat(false);
        const int ranged = unit->GetRangedCombat();
        strength += combat > ranged ? combat : ranged;
    }
    RecruitVector choices;
    choices.reserve(recruitFrom.size());
    for (const auto & unit : recruitFrom) {
        const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()));
        const auto & roles = definition->GetAiInfoCollection();
        bool possibleUnit = false;
        if (!unit || unit->IsDelayedDeath()) continue;
        for (unsigned int i = 0; i < m_teamDef->Requirements.size(); ++i) {
            const auto & requirement = m_teamDef->Requirements[i];
            const auto matchingTypes = std::count_if(
                roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                    return role->GetAiTypeHash() == requirement.UnitTagHash;
                });
            if (matchingTypes != 0) {
                if (requirement.MaxUnits >= 0 && m_perRequirement[i] >= requirement.MaxUnits) {
                    possibleUnit = false;
                    break;
                }
                if (requirement.MaxPercentage >= 0.0f) {
                    const float projected = static_cast<float>(m_perRequirement[i] + 1);
                    if (projected > requirement.MaxPercentage * static_cast<float>(members + 1)) {
                        possibleUnit = false;
                        break;
                    }
                }
                possibleUnit = true;
            } else if (requirement.MinPercentage > 0.0f && requirement.MinPercentage == 1.0f) {
                possibleUnit = false;
                break;
            }
        }
        if (possibleUnit) choices.push_back(unit);
    }
    const auto & heroManager = GameCore::Game::HeroesManager::Get();
    while (strength < (GameCore::FixedPoint(enemyStrength) + advantageNeeded).AsInt() && choices.size() != 0) {
        int bestDistance = -1;
        bool hasHero = false;
        auto best = choices.begin();
        for (auto it = choices.begin(); it != choices.end(); ++it) {
            const bool isHero = heroManager.GetUnitHeroClassType((*it)->GetType()) != GameCore::HeroClassTypes{-1};
            const int distance = map->GetPlotDistance((*it)->GetLocation(), m_opPositions[0]);
            if (isHero || (!hasHero && (bestDistance < 0 || distance < bestDistance))) {
                bestDistance = distance;
                hasHero = isHero;
                best = it;
            }
        }
        const int combat = (*best)->GetCombat(false);
        const int ranged = (*best)->GetRangedCombat();
        strength += combat > ranged ? combat : ranged;
        desiredUnits.push_back(*best);
        choices.erase(best);
    }
    if (desiredUnits.size() == 0 && log) {
        log->Message("%d, %d, %s, No recruits to match strength, , Enemy Str: %d / %3.1f, ",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                     opName.c_str(), enemyStrength, advantageNeeded.AsFloat());
    }
    for (const auto & unit : desiredUnits) {
        for (auto it = recruitFrom.begin(); it != recruitFrom.end(); ++it) {
            if (*it == unit) {
                recruitFrom.erase(it);
                break;
            }
        }
        if (log) {
            log->Message("%d, %d, %s, Recruiting strength, , Enemy Str: %d / %3.1f, %s",
                         GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), m_player->GetID(),
                         opName.c_str(), enemyStrength, advantageNeeded.AsFloat(),
                         GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()))->GetUnitType());
        }
    }
    return strength >= (GameCore::FixedPoint(enemyStrength) + advantageNeeded).AsInt();
}

// Linux XP2 RVA 0x215e420
int OperationTeam::UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength,
                               const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits) {
    if (!m_player) return 0;
    if (controllingTree != GameCore::IDType(-1)) {
        auto newEnd = std::remove_if(m_teamMembers.begin(), m_teamMembers.end(),
            [this, controllingTree](GameCore::IDType id) {
                const auto * unit = m_player->GetUnits().Find(id);
                return !unit || unit->IsDelayedDeath() || unit->GetAiController() != controllingTree;
            });
        m_teamMembers.resize(static_cast<unsigned int>(newEnd - m_teamMembers.begin()));
        if (clearNewUnits) m_newTeamMembers.clear();
    }
    const auto & requirements = m_teamDef->Requirements;
    m_perRequirement.assign(requirements.size(), 0);
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > active;
    active.assign(requirements.size(), true);
    const bool wasReady = m_isReady;
    m_isReady = false;
    m_isAtMinimums = true;
    unsigned int strength = 0;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (!unit) continue;
        const int combat = unit->GetCombat(false);
        const int ranged = unit->GetRangedCombat();
        const int bestCombat = combat > ranged ? unit->GetCombat(false) : unit->GetRangedCombat();
        const int damage = unit->GetDamage();
        strength += static_cast<unsigned int>(bestCombat);
        strength -= static_cast<unsigned int>(int(float(damage) * 0.1f));
        const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(unit->GetType()));
        const auto & roles = definition->GetAiInfoCollection();
        for (unsigned int i = 0; i < requirements.size(); ++i) {
            const auto & requirement = requirements[i];
            const unsigned int matches = static_cast<unsigned int>(std::count_if(
                roles.begin(), roles.end(), [&requirement](const GameCore::Definition::UnitAiInfo * const & role) {
                    return role->GetAiTypeHash() == static_cast<unsigned int>(requirement.UnitTagHash);
                }));
            if (matches != 0) {
                if (requirement.ReconsiderUntilReady && !lockTeams &&
                    unit->GetFormation()->GetUnitCount() == 1) {
                    auto * editableUnit = m_player->GetUnits().Find(id);
                    editableUnit->SetAiController(GameCore::IDType(-1));
                } else {
                    ++m_perRequirement[i];
                }
            }
            if (requirement.UnitRequirementHash != -1) {
                active[i] = false;
                for (auto otherId : m_teamMembers) {
                    const auto * member = m_player->GetUnits().Find(otherId);
                    if (!member) continue;
                    const auto * memberDefinition = GameCore::Definitions::GetUnitDefinitions().At(unsigned(member->GetType()));
                    const auto & memberRoles = memberDefinition->GetAiInfoCollection();
                    const auto dependencyMatches = std::count_if(
                        memberRoles.begin(), memberRoles.end(), [&requirement](
                            const GameCore::Definition::UnitAiInfo * const & role) {
                            return role->GetAiTypeHash() == static_cast<unsigned int>(requirement.UnitRequirementHash);
                        });
                    if (dependencyMatches != 0) {
                        active[i] = true;
                        break;
                    }
                }
            }
        }
    }

    const GameCore::UnitTypes previous = m_neededUnit;
    m_neededUnit = GameCore::UnitTypes(-1);
    const unsigned int memberCount = size();
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > satisfied;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > missing;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbidden;
    for (unsigned int i = 0; i < requirements.size(); ++i) {
        if (!active[i]) continue;
        const auto & requirement = requirements[i];
        const int have = m_perRequirement[i];
        const float minimum = requirement.MinPercentage * static_cast<float>(memberCount);
        if (requirement.MinUnits >= 0) {
            m_isAtMinimums &= have >= requirement.MinUnits;
            if (have < requirement.MinUnits) missing.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
            else satisfied.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        } else {
            m_isAtMinimums &= have >= int(minimum);
            if (static_cast<float>(have) < minimum) missing.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
            else satisfied.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        }
        if (requirement.MaxUnits >= 0) {
            if (have >= requirement.MaxUnits) forbidden.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        } else if (static_cast<float>(have + 1) >
                   requirement.MaxPercentage * static_cast<float>(memberCount + 1)) {
            forbidden.push_back(static_cast<unsigned int>(requirement.UnitTagHash));
        }
    }
    const auto enoughStrength = [this, enemy, enemyStrength, strength](float multiplier) {
        if (multiplier == 0.0f) return true;
        const GameCore::FixedPoint factor(multiplier);
        const auto extra = m_player->GetMilitaryAI().GetOperationAdvantage(factor, enemy, enemyStrength);
        const GameCore::FixedPoint required = extra + enemyStrength;
        return static_cast<int>(strength) >= required.AsInt();
    };
    m_isReady = m_isAtMinimums && enoughStrength(m_teamDef->StrengthAdvantage);
    m_isFullStrength = m_isReady && enoughStrength(m_teamDef->OngoingStrengthAdvantage);
    const auto & desired = missing.empty() ? satisfied : missing;
    if (previous != GameCore::UnitTypes(-1) && wasReady == m_isReady &&
        m_player->GetGrandStrategicAI().GetUnitProduction().HasUnitTagHashes(previous, desired, forbidden))
        m_neededUnit = previous;
    if (m_neededUnit == GameCore::UnitTypes(-1) || wasReady != m_isReady) {
        const GameCore::PlayerTypes enemyPlayer = enemy ? enemy->GetID() : GameCore::PlayerTypes(-1);
        m_neededUnit = m_player->GetGrandStrategicAI().GetUnitProduction().GetBestUnitWith(
            desired, forbidden, enemyPlayer);
    }
    return static_cast<int>(strength);
}

// Linux XP2 RVA 0x21604b0
int OperationTeam::FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName) {
    if (!m_player) return 0;
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(
        GameCore::AI::Operation::Operation::AI_OPERATION_LOGGING);
    m_hasEnemiesNear = false;
    m_teamTargets.clear();
    m_endangeredMembers.clear();
    GameCore::AI::CivKnowledge::ArmyInfo enemyUnits;
    const auto & visibility = GameCore::Context::Globals::GetPlayerVisibility(m_player->GetID());
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto & influence = m_player->GetInfluenceMap();
    const auto & targets = m_player->GetTargets();
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > enemyPositions;
    enemyPositions.reserve(m_teamMembers.size());
    m_localEnemyStrength = 0;
    m_localTeamStrength = 0;
    int sumX = 0;
    int sumY = 0;
    int memberCount = 0;
    for (auto id : m_teamMembers) {
        const auto * unit = m_player->GetUnits().Find(id);
        if (!unit || unit->IsDelayedDeath()) continue;
        const auto & location = unit->GetLocation();
        sumX += GameCore::Map::Hexspace::PlotXToX(location);
        sumY += location.y;
        ++memberCount;
        bool countedForTeamStrength = false;
        int incomingDamage = 0;
        for (const auto & target : targets) {
            const auto targetType = target.TargetType;
            const bool unitTarget = targetType >= GameCore::AI::TARGET_CIVILIAN &&
                                    targetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT;
            const bool districtTarget = targetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                                        targetType == GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT;
            if ((unitTarget || districtTarget) &&
                map->GetPlotDistance(location, target.Location) <=
                    int(2u * unsigned(unit->GetBaseMoves(GameCore::DomainTypes(-1))))) {
                if (!countedForTeamStrength) {
                    const auto * planner = unit->GetAiPlanner();
                    if (planner && planner->CanReach(target.Location, 1, unit->GetRange() > 0,
                                                      unsigned(unit->GetRange()), nullptr)) {
                        const int combat = unit->GetCombat(false);
                        const int ranged = unit->GetRangedCombat();
                        m_localTeamStrength += combat > ranged ? combat : ranged;
                        countedForTeamStrength = true;
                    }
                }
                const auto owner = unit->GetOwner();
                bool supported = false;
                const unsigned int layer = unit->GetLocationLayer();
                map->IterateRing(unit->GetPlot(), 1,
                    // Linux XP2 RVA 0x21644b0
                    [owner, &supported, map, layer](const GameCore::Map::Plot::Instance * plot) {
                        if (supported) return;
                        for (const auto & other : map->GetUnits().GetUnits(plot->GetLocation(), layer))
                            supported |= other.GetPlayer() == owner;
                    });
                const auto & key = target.TargetId;
                const GameCore::Unit::Instance * targetUnit = nullptr;
                int districtStrength = 0;
                if (key.GetType() == GameCore::Player::ComponentID::UNIT) {
                    targetUnit = GameCore::Unit::CManager::GetUnit(key);
                    if (targetUnit) {
                        const int distance = map->GetPlotDistance(targetUnit->GetLocation(), location);
                        if (targetUnit->IsCombat() && !supported &&
                            (influence.GetInfluence(location) > 0 || targetType == GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) &&
                            (distance <= targetUnit->GetMaxMoves() || distance <= targetUnit->GetRange())) {
                            const GameCore::FixedPoint defender(unit->GetCombat(false));
                            const int combat = targetUnit->GetCombat(false);
                            const int ranged = targetUnit->GetRangedCombat();
                            const GameCore::FixedPoint attacker(combat > ranged ? combat : ranged);
                            incomingDamage += GameCore::Rules::Combat::Get().CalculateUnitVsUnitDamage(
                                defender, GameCore::FixedPoint(0), attacker, GameCore::FixedPoint(0), true);
                        }
                    }
                } else if (key.GetType() == GameCore::Player::ComponentID::DISTRICT) {
                    const auto & ownerPlayer = GameCore::Context::Globals::GetPlayer(key.GetOwner());
                    const auto * district = ownerPlayer.GetDistricts().Find(key.GetID());
                    if (district && district->CanAttack() &&
                        map->GetPlotDistance(location, district->GetLocation()) <= district->GetAttackRange()) {
                        const GameCore::FixedPoint attack = district->GetAttackStrength(false);
                        const GameCore::FixedPoint defense(unit->GetCombat(false));
                        incomingDamage += GameCore::Rules::Combat::Get().CalculateDamage(
                            district, attack, unit, defense, GameCore::CombatTypes(0x2ec4ce4d), true);
                        districtStrength = attack.AsInt();
                    }
                }

                const auto existing = std::find_if(m_teamTargets.begin(), m_teamTargets.end(),
                    [&target](const GameCore::AI::AiTarget & other) { return other.TargetId == target.TargetId; });
                if (existing == m_teamTargets.end()) {
                    m_teamTargets.push_back(target);
                    enemyPositions.push_back(target.Location);
                    if (targetUnit) {
                        const int combat = targetUnit->GetCombat(false);
                        const int ranged = targetUnit->GetRangedCombat();
                        m_localEnemyStrength += combat > ranged ? combat : ranged;
                    } else {
                        m_localEnemyStrength += districtStrength;
                    }
                }
            }
            if (std::find(m_endangeredMembers.begin(), m_endangeredMembers.end(), unit->GetID()) !=
                m_endangeredMembers.end()) continue;
            if (incomingDamage > 0 && !unit->IsCombat()) {
                if (unit->GetFormation()->GetUnitCount() == 1 && unit->GetPlot()->GetUnitCount() == 1)
                    m_endangeredMembers.push_back(unit->GetID());
            } else if (unit->GetDamage() + incomingDamage > unit->GetMaxDamage()) {
                m_endangeredMembers.push_back(unit->GetID());
            }
        }
    }
    if (memberCount == 0) return 0;
    const int averageX = sumX / memberCount;
    const int averageY = sumY / memberCount;
    m_opPositions[3] = GameCore::PlotCoord(GameCore::Map::Hexspace::XToPlotX(averageX, averageY), averageY);
    if (int(enemyPlayer) == -1 || !m_player->IsAtWarWith(enemyPlayer)) {
        const auto & rally = m_opPositions[0];
        const auto & target = m_opPositions[1];
        const HEXVec start(float(GameCore::Map::Hexspace::PlotXToX(rally)), float(rally.y));
        HEXVec position(float(GameCore::Map::Hexspace::PlotXToX(target)), float(target.y));
        const HEXVec offset(position.x - start.x, position.y - start.y);
        const int distance = int(std::max({std::fabs(offset.x), std::fabs(offset.y), std::fabs(offset.z)}));
        if (distance != 0) {
            const HEXVec step(offset.x / distance, offset.y / distance);
            while (position.x != start.x || position.y != start.y || position.z != start.z) {
                const auto rounded = Hex::RoundToInt(position);
                const auto * plot = map->GetPlot(GameCore::Map::Hexspace::XToPlotX(rounded.i, rounded.j), rounded.j);
                if (!plot) break;
                const auto owner = plot->GetOwner();
                if (owner == m_player->GetID() || owner == GameCore::PlayerTypes{-1}) {
                    m_opPositions[5] = plot->GetLocation();
                    break;
                }
                if (m_player->GetDiplomacy().HasOpenBordersFrom(owner) ||
                    !GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().CanEnforceBorders()) {
                    m_opPositions[5] = plot->GetLocation();
                    break;
                }
                position.x -= step.x;
                position.y -= step.y;
                position.z = -position.x - position.y;
            }
            if (position.x == start.x && position.y == start.y && position.z == start.z)
                m_opPositions[5] = rally;
        } else {
            m_opPositions[5] = rally;
        }
    } else {
        m_opPositions[5] = m_opPositions[1];
    }
    if (enemyPositions.size() == 0) return 0;
    m_hasEnemiesNear = true;
    unsigned int enemySumX = 0;
    unsigned int enemySumY = 0;
    for (const auto & position : enemyPositions) {
        enemySumX += unsigned(GameCore::Map::Hexspace::PlotXToX(position));
        enemySumY += unsigned(position.y);
    }
    const unsigned int enemyCount = static_cast<unsigned int>(enemyPositions.size());
    const int midX = int(enemySumX / enemyCount + unsigned(averageX)) / 2;
    const int midY = int(enemySumY / enemyCount + unsigned(averageY)) / 2;
    m_opPositions[4] = GameCore::PlotCoord(GameCore::Map::Hexspace::XToPlotX(midX, midY), midY);
    if (log) {
        log->Message("%d, %s, %d, , Battle line, %d:%d, %d endangered",
                     GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), operationName,
                     enemyPlayer, m_opPositions[4].x, m_opPositions[4].y,
                     static_cast<int>(m_endangeredMembers.size()));
    }
    (void)enemyUnits;
    (void)visibility;
    return m_localEnemyStrength;
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e2f0
OperationTeam::~OperationTeam() = default;

// Linux XP2 RVA 0x21674e0
void OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    m_opPositions[OP_RALLY_POSITION] = rally;
}

// Linux XP2 RVA 0x21674f0
void OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    m_opPositions[OP_TARGET_POSITION] = target;
}

// Linux XP2 RVA 0x214f360
const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    return m_opPositions[int(point)];
}

// Linux XP2 RVA 0x2702cb0
bool OperationTeam::HasUnitListLocation(uint list) const {
    return list < m_memberStorageLocation.size();
}

// Linux XP2 RVA 0x21613c0
GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x21613f0
const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) const {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}

// Linux XP2 RVA 0x2160260
bool OperationTeam::HasUnit(const GameCore::Unit::Instance * unit) const {
    return std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end();
}

// Linux XP2 RVA 0x21601c0
void OperationTeam::AssignToTeam(GameCore::Unit::Instance * unit) {
    if (std::find(m_teamMembers.begin(), m_teamMembers.end(), unit->GetID()) != m_teamMembers.end())
        return;
    m_teamMembers.push_back(unit->GetID());
    m_newTeamMembers.push_back(unit->GetID());
}

// Linux XP2 RVA 0x215e180
OperationTeam::OperationTeam()
    : m_player(nullptr), m_teamDef(nullptr), m_isAtMinimums(false), m_isReady(false),
      m_isFullStrength(false), m_neededUnit(UnitTypes::NO_UNIT), m_hasEnemiesNear(false) {}

// Linux XP2 RVA 0x215e350
bool OperationTeam::IsReady(const GameCore::Player::Instance * player, bool isEmergency) const {
    if (!isEmergency || m_isReady) return m_isReady;
    const auto target = m_opPositions[OP_TARGET_POSITION];
    const auto& units = player->GetUnits();
    const auto& map = *Context::Globals::GetMap();
    for (auto id : m_teamMembers) {
        const auto* unit = units.Find(id);
        if (unit && map.GetPlotDistance(target, unit->GetLocation()) < 4) return true;
    }
    return m_isReady;
}

// Linux XP2 RVA 0x2161310
int OperationTeam::AddUnitList() {
    // Slot zero is the fallback for out-of-range requests.
    if (!m_memberStorage.size()) {
        m_memberStorage.push_back();
        m_memberStorageLocation.push_back();
    }
    m_memberStorage.push_back();
    m_memberStorageLocation.push_back();
    return int(m_memberStorage.size() - 1);
}

// Linux XP2 RVA 0x214f370
OperationTeam::const_iterator OperationTeam::begin() const {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x214f380
OperationTeam::const_iterator OperationTeam::end() const {
    return m_teamMembers.end();
}

// Linux XP2 RVA 0x26d7660
OperationTeam::iterator OperationTeam::begin() {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x26d7670
OperationTeam::iterator OperationTeam::end() {
    return m_teamMembers.end();
}

// Linux XP2 RVA 0x21602d0
void OperationTeam::RemoveUnit(GameCore::IDType unitId) {
    m_teamMembers.erase(std::remove(m_teamMembers.begin(), m_teamMembers.end(), unitId), m_teamMembers.end());
}

// Linux XP2 RVA 0x215dde0
bool OperationTeam::DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const {
    for (const FormationPairs & formation : m_formationPairs) {
        if (formation.FirstUnit == unit) {
            partner = formation.SecondUnit;
            location = formation.Location;
            return true;
        }
        if (formation.SecondUnit == unit) {
            partner = formation.FirstUnit;
            location = formation.Location;
            return true;
        }
    }
    return false;
}

} // namespace GameCore::AI::Operation
